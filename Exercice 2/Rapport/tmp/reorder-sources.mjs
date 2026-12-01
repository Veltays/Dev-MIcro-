import { readFile, writeFile, rename } from 'node:fs/promises';
import { resolve } from 'node:path';

const root = resolve('Rapport');
const intro = resolve(root, 'src/01-introduction.tex');
const content = await readFile(intro, 'utf8');
const split = content.indexOf('\\clearpage');
if (split < 0) throw new Error('Schema section not found.');
await writeFile(resolve(root, 'src/02-exercice-1.1.tex'), content.slice(split).replace(/^\\clearpage\s*/, ''), 'utf8');
await writeFile(intro, content.slice(0, split).trimEnd() + '\n', 'utf8');

const names = [
  ['02-Exercice 1.2', '03-exercice-1.2'],
  ['03-Exercice 1.3', '04-exercice-1.3'],
  ['04-Analyse', '05-analyse'],
  ['07-autre-interruption-externe', '06-autre-interruption-externe'],
  ['05-conclusion', '07-conclusion'],
  ['06-annexes', '08-annexes'],
];
for (const [oldName, newName] of names) {
  await rename(resolve(root, `src/${oldName}.tex`), resolve(root, `src/${newName}.tex`));
}
for (const name of ['rapport.tex', 'scripts/ray-code.mjs']) {
  const path = resolve(root, name);
  let text = await readFile(path, 'utf8');
  for (const [oldName, newName] of names) text = text.replaceAll(`src/${oldName}`, `src/${newName}`);
  if (name === 'rapport.tex') {
    text = text.replace('\\input{src/01-introduction}', '\\input{src/01-introduction}\n\n\\clearpage\n\\input{src/02-exercice-1.1}');
  }
  await writeFile(path, text, 'utf8');
}
console.log('Source files reordered and references updated.');
