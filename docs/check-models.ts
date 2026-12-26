// The models of the "Prova tu" boxes must agree with the C ones: random inputs through both. Run with `make models`.
import { execFileSync } from 'node:child_process';
import { CRITICAL, diskSchedule, pageFaults, rival, schedule, start, type Rivals } from './src/models.ts';

const calc = (...args: (string | number)[]) => execFileSync('../build/so-calc', args.map(String), { encoding: 'utf8' });
const random = (low: number, high: number) => low + Math.floor(Math.random() * (high - low + 1));
const many = <T>(n: number, make: (i: number) => T) => Array.from({ length: n }, (_, i) => make(i));
function same(ours: string, theirs: string, input: unknown) {
  if (ours !== theirs) throw new Error(`${JSON.stringify(input)}\n  docs/src/models.ts: ${ours}\n  so-calc:            ${theirs}`);
}

for (let round = 0; round < 100; round++) {
  const jobs = many(random(1, 5), () => ({ arrival: random(0, 9), burst: random(1, 9) }));
  const quantum = random(1, 5);
  for (const policy of ['fcfs', 'rr', 'spn', 'srtn']) {
    const ours = schedule(jobs, policy, quantum).map((i) => (i < 0 ? '.' : String.fromCharCode(65 + i))).join('');
    const out = calc('sched', policy, ...(policy === 'rr' ? [quantum] : []), ...jobs.map((j) => `${j.arrival}:${j.burst}`));
    same(ours, out.match(/^CPU: (.*)$/m)![1], { policy, quantum, jobs });
  }
  const refs = many(random(1, 15), () => random(1, 6)), frames = random(1, 5);
  for (const policy of ['fifo', 'lru', 'opt']) {
    const ours = pageFaults(refs, frames, policy).map((r, t) => `${refs[t]}${r.fault ? '*' : ''}`).join(' ');
    same(ours, calc('pages', policy, frames, ...refs).split('\n')[0].trim(), { policy, frames, refs });
  }
  const tracks = many(random(1, 9), () => random(0, 199)), head = random(0, 199);
  for (const policy of ['fcfs', 'sstf', 'scan', 'cscan']) {
    const ours = diskSchedule(tracks, head, policy);
    const [path, total] = calc('disk', policy, head, ...tracks).split('\n');
    same(`${[head, ...ours.order].join(' -> ')} ${ours.crossed}`, `${path.trim()} ${parseInt(total)}`, { policy, head, tracks });
  }
}
// The software protocols: the same number of reachable states, and both inside together only where the C model says so.
for (const row of calc('mutex').split('\n').filter((l) => /^(turn|check|set|back|dekker|peterson)/.test(l))) {
  const [protocol, states, together] = row.trim().split(/\s+/);
  const seen = new Map<string, Rivals>([[JSON.stringify(start()), start()]]);
  for (const s of seen.values()) for (const me of [0, 1]) seen.set(JSON.stringify(rival(s, me, protocol)), rival(s, me, protocol));
  const both = [...seen.values()].some((s) => s.pc.every((pc) => pc === CRITICAL));
  same(`${seen.size} ${both ? 'yes' : 'no'}`, `${states} ${together}`, protocol);
}
console.log('Models OK: 1100 random inputs and every interleaving of the protocols give the same answer in TypeScript and in C');
