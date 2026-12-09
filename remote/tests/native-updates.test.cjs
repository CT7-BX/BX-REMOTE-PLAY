const test=require('node:test');
const assert=require('node:assert/strict');
const native=require('../native-updates.js');
const name='IV0000-BRPM00002_00-BXNATIVESTREAM01.pkg';
const digest='a'.repeat(64);
function fixture(tag='beta-2026-12-08-r4'){
 return {tag_name:tag,prerelease:true,draft:false,published_at:'2026-12-08T23:59:00Z',
   assets:[{name, size:10813440,digest:'sha256:'+digest,
     browser_download_url:'https://github.com/CT7-BX/BX-REMOTE-PLAY/releases/download/'+tag+'/'+name}]};
}
test('only official BRPM00002 prereleases with a sha256 and canonical link are accepted',()=>{
 const data=native.safeRelease(fixture());
 assert.equal(data.sha256,digest);assert.match(data.downloadUrl,/BRPM00002/);
 const fake=fixture();fake.assets[0].browser_download_url='https://evil.example/pkg';
 assert.equal(native.safeRelease(fake),null);
 const noHash=fixture();delete noHash.assets[0].digest;
 assert.equal(native.safeRelease(noHash),null);
 const wrongTitle=fixture();wrongTitle.assets[0].name='BRPM00001.pkg';
 assert.equal(native.safeRelease(wrongTitle),null);
 assert.equal(native.safeRelease(fixture('beta-2026-12-08-r4?x=1')),null);
 assert.equal(native.safeRelease({...fixture(),draft:true}),null);
 assert.equal(native.safeRelease({...fixture(),prerelease:false}),null);
});
test('the newest official release is chosen despite unsorted results',()=>{
 const first=fixture('beta-2026-12-08-r3');
 first.published_at='2026-12-08T20:24:56Z';
 const second=fixture('beta-2026-12-08-r4');
 assert.equal(native.latest([first,{malicious:1},second]).tag,'beta-2026-12-08-r4');
 assert.throws(()=>native.latest([{}]),/no_verified_pkg/);
});
test('network request has no account credentials and rejects failed HTTP',async()=>{
 let options,requested;
 const data=await native.check(async(url,opts)=>{requested=url;options=opts;return {status:200,json:async()=>[fixture()]};});
 assert.equal(data.tag,'beta-2026-12-08-r4');
 assert.equal(options.credentials,'omit');assert.equal(options.cache,'no-store');
 assert.match(requested,/api.github.com\/repos\/CT7-BX\/BX-REMOTE-PLAY\/releases/);
 await assert.rejects(native.check(async()=>({status:404})),/releases_http/);
});
