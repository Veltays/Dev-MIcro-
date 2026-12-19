// Exporte les blocs lstlisting vers des images Ray.so.
import { chromium } from 'playwright';
import { readFile, mkdir } from 'node:fs/promises';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const sections = [
  {
    file: 'src/03-tp2-polling.tex',
    images: [
      'Rayso/tp2-set-pin-led.png',
      'Rayso/tp2-enable-adc.png',
      'Rayso/tp2-set-prescaler.png',
      'Rayso/tp2-select-channel.png',
      'Rayso/tp2-setup.png',
      'Rayso/tp2-loop.png',
    ],
  },
  {
    file: 'src/04-tp3-interruption.tex',
    images: [
      'Rayso/tp3-isr.png',
      'Rayso/tp3-set-pin-led.png',
      'Rayso/tp3-enable-adc.png',
      'Rayso/tp3-set-prescaler.png',
      'Rayso/tp3-select-channel.png',
      'Rayso/tp3-set-reference.png',
      'Rayso/tp3-enable-interrupt.png',
      'Rayso/tp3-setup.png',
      'Rayso/tp3-loop.png',
    ],
  },
];
const listing = /\\begin\{lstlisting\}\s*\r?\n([\s\S]*?)\\end\{lstlisting\}/g;
const browser = await chromium.launch();
try {
  const page = await browser.newPage({ viewport: { width: 1440, height: 1000 }, acceptDownloads: true });
  page.setDefaultTimeout(30000);
  for (const section of sections) {
    const texPath = resolve(root, section.file);
    const tex = await readFile(texPath, 'utf8');
    const matches = [...tex.matchAll(listing)];
    if (matches.length !== section.images.length)
      throw new Error(section.file + ': expected ' + section.images.length + ' code blocks, found ' + matches.length);
    for (const [index, match] of matches.entries()) {
      const code = match[1].replace(/\r\n/g, '\n').trimEnd();
      const hash = new URLSearchParams({
        language: 'cpp', darkMode: 'true', background: 'false', padding: '16',
        code: Buffer.from(code, 'utf8').toString('base64url'),
      });
      await page.goto('about:blank');
      await page.goto('https://ray.so/#' + hash, { waitUntil: 'domcontentloaded' });
      await page.locator('textarea').waitFor();
      await page.waitForFunction(expected => document.querySelector('textarea')?.value === expected, code);
      const switches = page.getByRole('switch');
      for (const [position, checked] of [[0, false], [1, true], [2, false]]) {
        if ((await switches.nth(position).getAttribute('aria-checked') === 'true') !== checked)
          await switches.nth(position).click();
      }
      await page.getByRole('radio', { name: '16', exact: true }).click();
      await page.evaluate(() => document.fonts.ready);
      await page.locator('code').waitFor();
      const image = section.images[index];
      const output = resolve(root, 'Assets/' + image);
      await mkdir(dirname(output), { recursive: true });
      const downloadPromise = page.waitForEvent('download', { timeout: 60000 });
      await page.getByRole('button', { name: 'Export as PNG', exact: true }).click();
      const download = await downloadPromise;
      await download.saveAs(output);
      console.log('PNG: ' + image);
    }
  }
} finally {
  await browser.close();
}
