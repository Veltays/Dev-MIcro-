// Re-render original PDF vectors, never upscale the previous screenshots.
import { spawnSync } from 'node:child_process';
import { readFile } from 'node:fs/promises';
import { resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
const root=resolve(dirname(fileURLToPath(import.meta.url)),'..');
const pdf=resolve(root,'Assets/References/ATmega2560-DS40002211A.pdf');
const crops=[
  ['TCCR1A',154,50,568],
  ['TCCR1B',156,75,415],
  ['TCNT1H',158,264,690],
  ['OCR1A',159,50,563],
  ['TIFR1',162,465,705],
  ['VecteurTimer1',101,147,724],
  ['CTC WGM',145,72,455],
];
const scale=4000/544;
for(const [name,page,top,bottom] of crops){
  const out=resolve(root,'Assets/References/datasheetScreen',name);
  const args=['-png','-transp','-singlefile','-f',`${page}`,'-l',`${page}`,'-r',`${72*scale}`,
    '-x',`${Math.round(34*scale)}`,'-y',`${Math.round(top*scale)}`,
    '-W','4000','-H',`${Math.round((bottom-top)*scale)}`,pdf,out];
  const result=spawnSync('pdftocairo',args,{encoding:'utf8'});
  if(result.status!==0) throw new Error(result.stderr);
  const png=await readFile(`${out}.png`);
  console.log(`${name}: ${png.readUInt32BE(16)}x${png.readUInt32BE(20)}, PNG type ${png[25]}`);
}
