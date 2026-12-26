// The models of lib/ that the "Prova tu" boxes run in the browser. check-models.ts compares them with build/so-calc.

export interface Job {
  arrival: number;
  burst: number;
}

/** lib/sched.c: who has the CPU at every instant (an index, or -1 for nobody). */
export function schedule(jobs: Job[], policy: string, quantum = 1): number[] {
  const left = jobs.map((j) => j.burst);
  const queue: number[] = [];
  const cpu: number[] = [];
  let running = -1, used = 0;
  const key = (i: number) => (policy === 'spn' ? jobs[i].burst : policy === 'srtn' ? left[i] : 0);
  for (let now = 0; left.some((l) => l > 0); now++) {
    // Who arrives now enters the queue before who is interrupted at this same instant.
    jobs.forEach((j, i) => j.arrival === now && queue.push(i));
    if (running >= 0 && (policy === 'rr' ? used === quantum : policy === 'srtn' && queue.some((i) => left[i] < left[running]))) {
      queue.push(running);
      running = -1;
    }
    if (running < 0 && queue.length) {
      running = queue.reduce((best, i) => (key(i) < key(best) ? i : best)); // ties go to who entered first
      queue.splice(queue.indexOf(running), 1);
      used = 0;
    }
    cpu.push(running);
    if (running >= 0) {
      used++;
      if (--left[running] === 0) running = -1;
    }
  }
  return cpu;
}

/** lib/memory.c: the frames after every reference, and whether it was a fault. */
export function pageFaults(refs: number[], frames: number, policy: string): { fault: boolean; frames: number[]; at: number }[] {
  const f: { page: number; loaded: number; used: number }[] = [];
  return refs.map((page, t) => {
    let at = f.findIndex((x) => x.page === page);
    const fault = at < 0;
    if (!fault) f[at].used = t;
    else {
      const next = (p: number) => refs.findIndex((r, i) => i > t && r === p);
      const score = (x: (typeof f)[0]) => (policy === 'fifo' ? t - x.loaded : policy === 'lru' ? t - x.used : next(x.page) < 0 ? Infinity : next(x.page));
      at = f.length < frames ? f.length : f.reduce((best, x, i) => (score(x) > score(f[best]) ? i : best), 0);
      f[at] = { page, loaded: t, used: t };
    }
    return { fault, frames: f.map((x) => x.page), at };
  });
}

/** lib/mutex.c: two processes that want the same critical section, one read or write at a time. */
export interface Rivals {
  pc: [number, number];
  flag: [number, number];
  turn: number;
}
export const CRITICAL = 9;
export const start = (): Rivals => ({ pc: [0, 0], flag: [0, 0], turn: 0 });
export function rival(from: Rivals, me: number, protocol: string): Rivals {
  const s: Rivals = { pc: [...from.pc], flag: [...from.flag], turn: from.turn };
  const other = 1 - me, pc = s.pc[me];
  const raise = (to: number) => ((s.flag[me] = 1), to);
  const lower = (to: number) => ((s.flag[me] = 0), to);
  const next = () => {
    if (pc === CRITICAL) {
      if (protocol === 'turn' || protocol === 'dekker') s.turn = other;
      return lower(0);
    }
    if (protocol === 'turn') return s.turn === me ? CRITICAL : 1;
    if (protocol === 'check-then-set') return pc === 2 ? raise(CRITICAL) : s.flag[other] ? 1 : 2;
    if (protocol === 'set-then-check') return pc === 0 ? raise(1) : s.flag[other] ? 1 : CRITICAL;
    if (protocol === 'back-off') return pc !== 1 ? raise(1) : s.flag[other] ? lower(2) : CRITICAL;
    if (protocol === 'dekker') {
      if (pc === 0 || pc === 5) return raise(1);
      if (pc === 1) return s.flag[other] ? 2 : CRITICAL;
      if (pc === 2) return s.turn === me ? 1 : 3;
      return pc === 3 ? lower(4) : s.turn === me ? 5 : 4;
    }
    if (pc === 0) return raise(1);
    if (pc === 1) return (s.turn = other), 2;
    return pc === 2 ? (s.flag[other] ? 3 : CRITICAL) : s.turn === me ? CRITICAL : 2;
  };
  s.pc[me] = next();
  return s;
}

/** lib/disk.c: the tracks in the order the head serves them, and how many it crosses. */
export function diskSchedule(tracks: number[], head: number, policy: string): { order: number[]; crossed: number } {
  const left = [...tracks], order: number[] = [];
  let up = true, crossed = 0;
  const go = (to: number) => {
    crossed += Math.abs(to - head);
    head = to;
  };
  while (left.length) {
    let ahead = left.filter((t) => policy === 'fcfs' || policy === 'sstf' || (up ? t >= head : t <= head));
    if (!ahead.length) {
      if (policy === 'cscan') go(Math.min(...left));
      else up = !up;
      ahead = left.filter((t) => (up ? t >= head : t <= head));
    }
    const next = policy === 'fcfs' ? ahead[0] : ahead.reduce((best, t) => (Math.abs(t - head) < Math.abs(best - head) ? t : best));
    left.splice(left.indexOf(next), 1);
    go(next);
    order.push(next);
  }
  return { order, crossed };
}
