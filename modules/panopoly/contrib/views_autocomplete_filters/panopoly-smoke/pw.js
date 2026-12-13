const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch(); const p = await b.newPage({deviceScaleFactor: 2});
  const errs=[]; p.on('console', m => { if (m.type()==='error') errs.push(m.text()); }); p.on('pageerror', e=>errs.push(e.message));
  await p.goto('http://localhost:8080/vaf-test');
  console.log('autocomplete hidden:', await p.getAttribute('#edit-title-autocomplete','value'));
  await p.click('#edit-title'); await p.keyboard.type('App', {delay: 100});
  await p.waitForSelector('#autocomplete li', {timeout: 5000});
  console.log('items:', await p.$$eval('#autocomplete li', ls => ls.map(l => l.textContent.trim())));
  await p.screenshot({path: '/tmp/vaf-autocomplete.png'});
  await p.keyboard.press('ArrowDown'); await p.keyboard.press('Enter');
  console.log('value:', await p.inputValue('#edit-title'));
  await p.waitForTimeout(1500); console.log('url after enter:', p.url());
  await p.click('#edit-submit-vaf-test'); await p.waitForTimeout(2000); console.log('url:', p.url());
  console.log('results:', await p.$$eval('.view-content .views-field-title', ls => ls.map(l => l.textContent.trim())));
  console.log('errors:', errs); await b.close();
})();
