import { readdir, readFile, writeFile, rename } from 'node:fs/promises';
import { resolve, relative, basename, dirname, join } from 'node:path';

const root = resolve('Rapport');
async function files(folder) {
  const result = [];
  for (const item of await readdir(folder, { withFileTypes: true })) {
    if (['node_modules', 'tmp', '.git'].includes(item.name)) continue;
    const path = join(folder, item.name);
    if (item.isDirectory()) result.push(...await files(path));
    else result.push(path);
  }
  return result;
}
const all = await files(root);
const descriptive = {
  'VecteurInterup.png': 'table-vecteurs-interruption-originale.png',
  'EICRB.png': 'registre-eicrb-original.png',
  'EIMSK.png': 'registre-eimsk-original.png',
  'PORT et DDR.png': 'configuration-ddr-port-pud.png',
  'PullUp.png': 'schema-pull-up-externe.png',
  'datasheet-page101.png': 'datasheet-vecteurs-page-101.png',
  'datasheet-page111.png': 'datasheet-eicrb-eimsk-page-111.png',
  'logo-hepl-hd.png': 'logo-hepl-haute-resolution.png',
};
const changes = [];
for (const path of all.filter(path => /\.png$/i.test(path))) {
  const parts = relative(join(root, 'Assets'), path).split(/[\\/]/);
  const section = parts[0];
  let prefix;
  if (section.startsWith('1.')) prefix = section.split(' - ')[0] + '-';
  else if (section === 'Analyse') prefix = 'analyse-';
  else prefix = parts.includes('Archives') ? 'archive-' : 'commun-';
  const oldName = basename(path);
  const name = prefix + (descriptive[oldName] ?? oldName).toLowerCase();
  changes.push([oldName, name]);
  await rename(path, join(dirname(path), name));
}
for (const path of all.filter(path => /\.(tex|mjs|json|md)$/i.test(path))) {
  let content = await readFile(path, 'utf8');
  for (const [oldName, name] of changes) content = content.replaceAll(oldName, name);
  await writeFile(path, content, 'utf8');
}
console.log(`${changes.length} images renamed; LaTeX and script references updated.`);
