import { chromium } from 'playwright';
import { readFile, readdir, mkdir, writeFile } from 'node:fs/promises';
import { resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
async function findSources(folder) {
  const found=[];
  for (const entry of await readdir(folder,{withFileTypes:true})) {
    if (entry.name.startsWith('.') || ['node_modules','Rapport'].includes(entry.name)) continue;
    const path=resolve(folder,entry.name);
    if(entry.isDirectory()) found.push(...await findSources(path));
    else if(entry.name==='main.cpp') found.push(path);
  }
  return found;
}
const sources=await findSources(resolve(root,'..'));
const texFiles=['02-exercice-1.1.tex','03-exercice-1.2.tex','04-exercice-1.3.tex','05-exercice-1.4.tex'];
const items=[];
for (const texFile of texFiles) {
  const tex=await readFile(resolve(root,'src',texFile),'utf8');
  for(const match of tex.matchAll(/\\codeimage\{[^\n]*?\}\{(\d_\d(?:_\d)?_(.+?))\}/g)) {
    const name=match[1], part=match[2], id=name.slice(0,-part.length-1).replaceAll('_','.');
    const path=sources.find(p=>p.split(/[\\/]/).some(s=>s.startsWith(`${id} -`) || s.startsWith(`Exercice ${id} -`)));
    if(!path) throw new Error(`Missing source: ${id}`);
    const source=(await readFile(path,'utf8')).replaceAll('\r\n','\n');
    let code;
    if(part==='initialisation') {
      const end=source.search(/^(?:volatile |bool |void |uint8_t |ISR\()/m);
      code=source.slice(0,end).trimEnd();
    } else if(part==='global_value') {
      code=source.match(/^(?:volatile )?bool value[^\n]*/m)?.[0];
    } else {
      const start=source.search(new RegExp(`^(?:(?:void|uint8_t) ${part}\\([^)]*\\)|ISR\\(${part}\\))[ \\t\\n]*\\{`,'m'));
      if(start<0) throw new Error(`Missing function: ${name}`);
      const tail=source.slice(start);
      const end=tail.search(/^\}/m);
      if(end<0) throw new Error(`Unclosed function: ${name}`);
      code=tail.slice(0,end+1);
    }
    if(!code || !source.includes(code)) throw new Error(`Not an exact source slice: ${name}`);
    items.push({name,source:path,code});
  }
}
await mkdir(resolve(root,'Assets/Rayso'),{recursive:true});
const browser = await chromium.launch();
try {
  const page = await browser.newPage({ viewport: { width: 1920, height: 1600 }, acceptDownloads: true });
  const filter=process.argv.find(arg=>arg.startsWith('--only='))?.slice(7);
  const selected=filter ? items.filter(item=>new RegExp(filter).test(item.name)) : items;
  for(const [index,item] of selected.entries()) {
    const hash=new URLSearchParams({language:'cpp',darkMode:'true',background:'false',padding:'16',title:' ',code:Buffer.from(item.code).toString('base64url')});
    await page.goto('about:blank');
    await page.goto(`https://ray.so/#${hash}`,{waitUntil:'networkidle'});
    await page.waitForFunction(code=>document.querySelector('textarea')?.value===code,item.code);
    for(const [position,checked] of [[0,false],[1,true],[2,false]]) {
      const sw=page.getByRole('switch').nth(position);
      if((await sw.getAttribute('aria-checked')==='true')!==checked) await sw.click();
    }
    await page.getByRole('radio',{name:'16',exact:true}).click();
    if((await page.getByRole('combobox').nth(1).innerText()).trim()!=='C++') {
      await page.getByRole('combobox').nth(1).click();
      await page.getByRole('option',{name:'C++',exact:true}).click();
    }
    await page.evaluate(async code=>{
      await document.fonts.ready;
      const frame=document.querySelector('[class*="_frame "]') || document.querySelector('.B_3GKG_frame');
      const width=Math.max(1000,Math.ceil(Math.max(...code.split('\n').map(l=>l.length))*8.6+136));
      frame.style.width=`${width}px`;
      frame.style.maxWidth='none';
      frame.style.transform='none';
      let parent=frame.parentElement;
      while(parent && !parent.className.includes('frameContainer')) {
        parent.style.width=`${width}px`;parent.style.maxWidth='none';parent=parent.parentElement;
      }
    },item.code);
    const promise=page.waitForEvent('download',{timeout:60000});
    await page.getByRole('button',{name:'Export as PNG',exact:true}).click();
    const download=await promise;
    const output=resolve(root,'Assets/Rayso',`${item.name}.png`);
    await download.saveAs(output);
    const png=await readFile(output);
    const width=png.readUInt32BE(16),height=png.readUInt32BE(20);
    if(width<3840) throw new Error(`Export below 4K: ${item.name} ${width}x${height}`);
    const alpha=await page.evaluate(async data=>{
      const img=new Image();img.src=`data:image/png;base64,${data}`;await img.decode();
      const canvas=document.createElement('canvas');canvas.width=1;canvas.height=1;
      const ctx=canvas.getContext('2d');ctx.drawImage(img,0,0);return ctx.getImageData(0,0,1,1).data[3];
    },png.toString('base64'));
    if(alpha!==0) throw new Error(`Nontransparent background: ${item.name}`);
    console.log(`${index+1}/${selected.length}: ${item.name} ${width}x${height}, transparent`);
    if(process.argv.includes('--one')) break;
  }
} finally {
  await browser.close();
}
