// bookfile.py's printer: node bookprint.js PAGE.html PRINT.css NUMBERS.json OUT.pdf WIDTH HEIGHT
// Rearranges the web guidebook into book pages, then prints it. NUMBERS maps a link's target to its page (empty the first time).
const fs = require('fs'), {chromium} = require('playwright');
(async () => {
  const [, , page, css, numbers, out, wide, high] = process.argv;
  const browser = await chromium.launch(), p = await browser.newPage({viewport: {width: +wide, height: +high}});
  await p.goto('file://' + page);
  const names = await p.evaluate(nums => {
    const all = (q, at = document) => [...at.querySelectorAll(q)];
    const number = a => { const i = document.createElement('i'); i.className = 'pg'; i.textContent = nums[a.hash.slice(1)] || '000'; return i; };
    document.documentElement.dataset.theme = 'light';
    all('script').forEach(s => s.remove());
    all('[hidden]').forEach(e => { if (!e.matches('.none')) e.hidden = false; });
    all('details').forEach(d => { d.open = true; });

    // Contents: page numbers where the web page has levels.
    all('.toc a').forEach(a => { a.querySelector('em')?.remove(); a.append(number(a)); });
    all('.world p').forEach(e => { e.textContent = e.textContent.replace('Tap a number to open its chapter.', 'Each number is a chapter.'); });
    all('.globe').forEach(g => { const [w, h] = getComputedStyle(g.firstChild).aspectRatio.split('/').map(Number); g.style.setProperty('--shape', w / h); });

    // Each chapter: title, facts, intro and its stops on one sheet; then the rest.
    const names = [];
    all('.chapter').forEach(c => {
      names.push([c.id, c.querySelector('h2').textContent]);
      const front = document.createElement('div'), stops = document.createElement('nav');
      front.className = 'front';
      stops.className = 'stops';
      all('.tabs a', c).forEach(a => { const b = a.cloneNode(true); b.append(number(a)); stops.append(b); });
      stops.classList.toggle('long', stops.children.length > 14);
      c.prepend(front);
      ['.opener', '.facts', '.intro', '.legend'].forEach(q => { const e = c.querySelector(q); if (e && e.children.length + e.textContent.length) front.append(e); else e?.remove(); });
      const picture = front.querySelector('.opener .m');
      if (picture) { const box = document.createElement('div'); box.className = 'hero'; picture.before(box); box.append(picture); }
      front.append(stops);
      c.style.page = c.id;  // its own running foot, see below
      const list = c.querySelector('.challenge');
      if (list) (c.matches('.dex') ? c : list).style.page = c.id + '-red';
    });

    // Paper can't be tapped.
    all('.challenge .fine').forEach(e => { e.textContent = e.textContent.replace('Tap a Pokémon when', 'Fill in the ball when'); });
    all('.challenge .count').forEach(e => { e.innerHTML = '<b>' + e.textContent.match(/of (\d+)/)[1] + '</b> to catch' + (e.closest('.dex') ? '' : ' in this chapter'); });
    all('.dex .challenge li>a, .from a').forEach(a => { a.textContent = a.textContent.replace(/^Ch\. \d+: /, ''); a.append(' ', number(a)); });
    all('.from .pg').forEach(i => { i.textContent = 'p. ' + i.textContent; });
    all('.dex .challenge .pg').forEach(i => { i.textContent = 'p. ' + i.textContent; });
    return names;
  }, JSON.parse(fs.readFileSync(numbers)));
  // An Oak's list has a red sheet, so it needs a page style of its own too.
  const quote = s => '"' + s.replace(/["\\]/g, '\\$&') + '"', foot = 'font:italic 700 13px Kanit,sans-serif;color:#5d5470;vertical-align:top;padding-top:8px';
  await p.addStyleTag({content: fs.readFileSync(css, 'utf8') +
    `@page{size:${wide}px ${high}px;margin:0}` + '@page full{margin:0}' +
    names.map(([id, name]) => `@page ${id}{margin:26px 0 40px;background:#fffdf6;@bottom-left{content:${quote(name)};${foot};padding-left:34px}@bottom-right{content:counter(page);${foot};padding-right:34px;font-size:18px}}` +
      `@page ${id}-red{margin:26px 0 40px;background:#d8262f;@bottom-left{content:${quote(name)};${foot};color:#fff;padding-left:34px}@bottom-right{content:counter(page);${foot};color:#fff;padding-right:34px;font-size:18px}}`).join('')});
  await p.emulateMedia({media: 'print'});
  await p.evaluate(async () => {
    await document.fonts.ready;
    // A tall map shrinks until it leaves room for words on its sheet.
    document.querySelectorAll('.map .canvas').forEach(c => {
      const TALL = c.closest('.maps').nextElementSibling?.matches('.trainers') ? 560 : 640;  // its trainers belong next to it
      const {width, height} = c.getBoundingClientRect();
      if (height <= TALL) return;
      const map = c.closest('.map'), w = Math.round(width * TALL / height);
      if (getComputedStyle(map).display === 'grid') map.style.gridTemplateColumns = w + 'px 1fr';
      else if (map.querySelector('.key, .answer')) { c.style.width = w + 'px'; c.style.margin = 'auto'; }
      else map.style.maxWidth = w + 6 + 'px';
    });
  });
  await p.pdf({path: out, preferCSSPageSize: true, printBackground: true, tagged: false, timeout: 0});
  await browser.close();
})();
