// Run from any folder: node Rapport/scripts/ray-code.mjs
// First use: npm install --prefix Rapport/scripts
// Then: npx --prefix Rapport/scripts playwright install chromium
import { chromium } from 'playwright';
import { readFile, writeFile, mkdir } from 'node:fs/promises';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const sections = [
  {
    file: 'src/06-autre-interruption-externe.tex',
    images: [
      'Autre interruption externe/images/code/autre-interruption-externe-int5.png',
    ],
  },
  {
    file: 'src/03-exercice-1.2.tex',
    heights: [0.48, 0.35, 0.41, 0.25, 0.35, 0.25, 0.35, 0.20],
    images: [
      '1.2.1 - Arduino Polling/images/code/1.2.1-programme-principal.png',
      '1.2.2 - Arduino Interruption/images/code/1.2.2-configuration-interruption.png',
      '1.2.2 - Arduino Interruption/images/code/1.2.2-traitement-appui.png',
      '1.2.3 - Registre Polling/images/code/1.2.3-macros-registres.png',
      '1.2.3 - Registre Polling/images/code/1.2.3-entrees-sorties-registres.png',
      '1.2.4 - Registre Interruption/images/code/1.2.4-configuration-int4.png',
      '1.2.4 - Registre Interruption/images/code/1.2.4-routine-int4-antirebond.png',
      '1.2.bonus - Registre Interruption/images/code/1.2.bonus-pull-up-interne-pe4.png',
    ],
  },
  {
    file: 'src/04-exercice-1.3.tex',
    height: 0.62,
    sources: [
      '../Exercice 1.3 - Led/Arduino - delay/src/main.cpp',
      '../Exercice 1.3 - Led/Arduino - millis/src/main.cpp',
      '../Exercice 1.3 - Led/Registre - millis/src/main.cpp',
    ],
    images: [
      '1.3.1 - Arduino delay/images/code/1.3.1-clignotement-delay.png',
      '1.3.2 - Arduino millis/images/code/1.3.2-clignotement-millis.png',
      '1.3.3 - Registre millis/images/code/1.3.3-clignotement-registres-millis.png',
    ],
  },
  {
    file: 'src/05-analyse.tex',
    images: [
      'Analyse/images/code/analyse-activation-interruptions-sreg.png',
      'Analyse/images/code/analyse-temporisation-millis.png',
      'Analyse/images/code/analyse-operateur-et-binaire.png',
      'Analyse/images/code/analyse-test-bit-registre.png',
      'Analyse/images/code/analyse-masque-binaire.png',
      'Analyse/images/code/analyse-operateur-ou-binaire.png',
      'Analyse/images/code/analyse-operateur-non-binaire.png',
      'Analyse/images/code/analyse-decalage-gauche.png',
      'Analyse/images/code/analyse-configuration-broches-d2-d13.png',
      'Analyse/images/code/analyse-vecteur-int4-drapeau.png',
      'Analyse/images/code/analyse-eicrb-front-descendant.png',
      'Analyse/images/code/analyse-activation-int4-eimsk.png',
      'Analyse/images/code/analyse-configuration-ddr-port.png',
      'Analyse/images/code/analyse-bits-isc41-isc40.png',
    ],
  },
];

// Keep each original listing in an ignored LaTeX block for future exports.
const blocks = /% rayso-begin[\s\S]*?% rayso-end|\\begin\{lstlisting\}[\s\S]*?\\end\{lstlisting\}/g;
const listing = /\\begin\{lstlisting\}\s*\r?\n([\s\S]*?)\\end\{lstlisting\}/;
const browser = await chromium.launch();
try {
  const page = await browser.newPage({ viewport: { width: 1440, height: 1000 }, acceptDownloads: true });
  page.setDefaultTimeout(30000);

  // Pass a LaTeX file as an optional argument to export only that section.
  const selected = sections.filter(section => !process.argv[2] || section.file === process.argv[2]);
  if (!selected.length) throw new Error('Unknown LaTeX file. Check the sections list.');
  for (const section of selected) {
    const texPath = resolve(root, section.file);
    const tex = await readFile(texPath, 'utf8');
    const matches = [...tex.matchAll(blocks)];
    if (matches.length !== section.images.length) {
      throw new Error(`${section.file}: update the image names for the ${matches.length} code blocks.`);
    }
    const replacements = [];

    for (const [index, match] of matches.entries()) {
      const source = section.sources
        ? await readFile(resolve(root, section.sources[index]), 'utf8')
        : match[0].match(listing)[1];
      const code = source.replace(/\r\n/g, '\n').trimEnd();
      const imagePath = `Assets/${section.images[index]}`;
      const output = resolve(root, imagePath);
      const hash = new URLSearchParams({
        language: 'cpp', darkMode: 'true', background: 'false', padding: '16',
        code: Buffer.from(code, 'utf8').toString('base64url'),
      });
      // Ray.so reads the code from the link when the page opens.
      await page.goto('about:blank');
      await page.goto(`https://ray.so/#${hash}`, { waitUntil: 'domcontentloaded' });
      await page.locator('textarea').waitFor();
      await page.waitForFunction(expected => document.querySelector('textarea')?.value === expected, code);

      const switches = page.getByRole('switch');
      for (const [position, checked] of [[0, false], [1, true], [2, false]]) {
        if ((await switches.nth(position).getAttribute('aria-checked') === 'true') !== checked) {
          await switches.nth(position).click();
        }
      }
      await page.getByRole('radio', { name: '16', exact: true }).click();
      if ((await page.getByRole('combobox').nth(1).innerText()).trim() !== 'C++') {
        await page.getByRole('combobox').nth(1).click();
        await page.getByRole('option', { name: 'C++', exact: true }).click();
      }
      await page.evaluate(() => document.fonts.ready);
      await page.locator('code').waitFor();

      await mkdir(dirname(output), { recursive: true });
      const downloadPromise = page.waitForEvent('download', { timeout: 60000 });
      await page.getByRole('button', { name: 'Export as PNG', exact: true }).click();
      const download = await downloadPromise;
      await download.saveAs(output);
      const png = await readFile(output);
      if (png.subarray(0, 8).toString('hex') !== '89504e470d0a1a0a') {
        throw new Error(`Invalid PNG: ${output}`);
      }
      console.log(`PNG: ${imagePath}`);

      replacements.push([
        '% rayso-begin',
        '\\iffalse',
        '\\begin{lstlisting}',
        code,
        '\\end{lstlisting}',
        '\\fi',
        '\\begin{center}',
        `    \\includegraphics[width=0.85\\textwidth,height=${section.heights?.[index] ?? section.height ?? 0.35}\\textheight,keepaspectratio]{${imagePath}}`,
        '\\end{center}',
        '% rayso-end',
      ].join('\n'));
    }

    let index = 0;
    await writeFile(texPath, tex.replace(blocks, () => replacements[index++]), 'utf8');
  }
} finally {
  await browser.close();
}
