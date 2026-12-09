const test=require('node:test');
const assert=require('node:assert/strict');
const health=require('../health-center.js');
test('diagnoses a previously observed v15 stale lock',()=>{
 const r=health.parse('BX persistent transport candidate\nbuild=v15\nphase=already_running_or_stale_lock\nerror_code=0\nclock_ms=6456912\n');
 assert.equal(r.phase,'already_running_or_stale_lock');
 assert.match(r.action,/Reinicie o PS4/);
});
test('diagnoses installation copy error without exposing config secrets',()=>{
 const r=health.parse('BX Native installer R3\nstatus=copy_or_sync_failed\nstatus_code=5\nprivate_data=do_not_show\nplayer_key=secret\n');
 assert.equal(r.installCode,'5');assert.equal(r.status,'copy_or_sync_failed');
 assert.ok(!JSON.stringify(r).includes('secret'));
});
test('diagnoses active state and rejects unknown arbitrary log content',()=>{
 assert.equal(health.parse('phase=session_active\nbuild=v16\n').recognized,true);
 const r=health.parse('phase=https://evil.example\nBearer=SECRET\n');
 assert.equal(r.recognized,false);assert.ok(!JSON.stringify(r).includes('evil'));
 assert.throws(()=>health.parse('a'.repeat(8193)),/invalid_report/);
});
