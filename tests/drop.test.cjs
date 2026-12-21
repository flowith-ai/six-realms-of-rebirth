'use strict';
const test = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const {matchesPost} = require('../docs/drop.js');
const post = 'https://x.com/Example/status/1234567890123456789';

test('one account and one post, with optional X share parameters', () => {
  for (const input of [post, post + '?s=20&t=copy', ' ' + post + '/ ', post.replace('Example', 'example')]) {
    assert.equal(matchesPost(input,post), true);
  }
  for (const input of [
    post.slice(0,-1)+'8', post.replace('Example','Other'), post.replace('x.com','x.com.invalid'),
    post.replace('x.com','x.com@invalid.test'), post.replace('x.com','invalid.test@x.com'),
    post.replace('https:', 'http:'), post.replace('/Example/', '/other/../Example/'),
    post + '/video/1', post + '0', 'https://x.com/Other/status/42?link=' + post,
    post.replace('Example','Example%2F'), '', null, undefined
  ]) assert.equal(matchesPost(input,post), false, String(input));
  for (const config of ['', null, undefined, 'bad URL']) assert.equal(matchesPost(post,config), false);
});

async function page(fetch) {
  const nodes = new Map();
  const get = id => {
    if (!nodes.has(id)) nodes.set(id, {hidden:true,removeAttribute(){},setAttribute(){},focus(){}});
    return nodes.get(id);
  };
  const document = {getElementById:get, querySelectorAll:()=>[], documentElement:{}, addEventListener(){}};
  vm.runInNewContext(fs.readFileSync(require.resolve('../docs/drop.js'),'utf8'),
    {fetch,document,URL,location:{href:'https://example.test/'}});
  await new Promise(resolve=>setImmediate(resolve));
  return {get, submit(value) {
    get('post-url').value = value;
    get('claim').onsubmit({preventDefault(){}});
  }};
}
const data = post => ({ok:true,json:async()=>({post,community:'https://flowith.io/community/six-realms-of-rebirth'})});

test('missing configuration and failed requests always leave every download closed', async () => {
  for (const fetch of [async()=>data(''),async()=>data('malformed'),async()=>({ok:false}),async()=>{throw Error('offline')}]) {
    const {get,submit} = await page(fetch);
    submit(post);
    for (const id of ['community','source','archive','video-link','zh-film','en-film']) assert.equal(get(id).href,undefined);
    assert.ok(get('available').hidden);
  }
});

test('only the original post unlocks the kit, community and both film links',async()=>{
  const {get,submit} = await page(async()=>data(post));
  assert.equal(get('claim').hidden,false);
  submit(post.replace('Example','Other'));
  assert.ok(get('available').hidden);
  assert.equal(get('community').href,undefined);
  submit(post+'?s=20');
  assert.equal(get('available').hidden,false);
  for (const id of ['archive','source','zh-film','en-film','community']) assert.match(get(id).href,/six-realms-of-rebirth/);
});
