// Tiny regex highlighter for the languages shown on the site and in the docs.
const ALIAS: Record<string, string> = { h: 'c', bash: 'sh', shell: 'sh', console: 'sh', zsh: 'sh', py: 'python' };
const LANG: Record<string, [string, string][]> = {
  c: [
    ['c', '//.*|/\\*[\\s\\S]*?\\*/'],
    ['m', '^\\s*#\\s*\\w+'],
    ['s', `L?"(?:\\\\.|[^"\\\\])*"|'(?:\\\\.|[^'\\\\])+'`],
    ['k', '\\b(?:break|case|const|continue|default|do|else|enum|extern|for|goto|if|return|sizeof|static|struct|switch|typedef|union|volatile|while|NULL)\\b'],
    ['t', '\\b(?:void|char|short|int|long|unsigned|signed|float|double|[a-z_]+_t|HANDLE|DWORD|BOOL|LPVOID|SOCKET|WINAPI|[A-Z][A-Z_]*_INFORMATION|STARTUPINFO)\\b'],
    ['f', '\\b[A-Za-z_]\\w*(?=\\()'],
    ['n', '\\b0x[\\da-fA-F]+\\b|\\b\\d+(?:\\.\\d+)?\\b'],
  ],
  python: [
    ['c', '#.*'],
    ['s', `"""[\\s\\S]*?"""|f?"[^"\\n]*"|f?'[^'\\n]*'`],
    ['k', '\\b(?:import|from|def|return|if|elif|else|for|in|while|with|as|not|and|or|is|None|True|False|lambda|class)\\b'],
    ['f', '\\b[a-z_]\\w*(?=\\()'],
    ['n', '\\b\\d+\\b'],
  ],
  sh: [
    ['c', '(?:^|\\s)#.*'],
    ['s', `'[^']*'|"[^"]*"`],
    ['f', '^\\s*(?:sudo\\s+)?[A-Za-z][\\w.-]*'],
    ['k', '(?<=\\s)--?[\\w-]+(?:=\\S+)?|\\b[A-Z_]+=\\S+'],
  ],
};
export const esc = (s: string) => s.replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]!);
/** The code `src` as HTML, with tokens of the known languages wrapped in `tok-*` spans and everything escaped. */
export function highlight(src: string, lang: string) {
  const rules = LANG[ALIAS[lang] ?? lang];
  if (!rules) return esc(src);
  const re = new RegExp(rules.map(([, r]) => `(${r})`).join('|'), 'gm');
  let out = '';
  let last = 0;
  for (const m of src.matchAll(re)) {
    const i = m.slice(1).findIndex((g) => g !== undefined);
    out += esc(src.slice(last, m.index)) + `<span class="tok-${rules[i][0]}">${esc(m[0])}</span>`;
    last = m.index! + m[0].length;
  }
  return out + esc(src.slice(last));
}
