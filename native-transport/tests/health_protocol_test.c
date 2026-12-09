#define _POSIX_C_SOURCE 200809L
#include "../health_protocol.h"
#include <assert.h>
#include <unistd.h>
int main(void){
 BXHealth h=bx_health_from_reports(
 "build=v16\nphase=already_running_or_stale_lock\nerror_code=0\n",NULL,NULL);
 assert(h.code==BX_HEALTH_LEGACY_LOCK);
 h=bx_health_from_reports("build=v16\nphase=wss_connect_retry\nerror_code=4\n",NULL,NULL);
 assert(h.code==BX_HEALTH_NETWORK_RETRY&&h.error_code==4);
 h=bx_health_from_reports("phase=session_active\nbuild=v16\n",NULL,NULL);
 assert(h.code==BX_HEALTH_OK);
 h=bx_health_from_reports("phase=relay_idle\n", "phase=already_running\n",NULL);
 assert(h.code==BX_HEALTH_ALREADY_RUNNING);
 h=bx_health_from_reports("phase=session_active\n",NULL,"status=copy_or_sync_failed\nstatus_code=5\n");
 assert(h.code==BX_HEALTH_INSTALL_FAILED&&h.installation_status==5);
 h=bx_health_from_reports("phase=already_running_or_stale_lock\\n",NULL,"status=installed\\nstatus_code=0\\n");
 assert(h.code==BX_HEALTH_INSTALLED_PENDING_START&&h.installation_status==0);
 h=bx_health_from_reports("phase=configuration_required\n",NULL,NULL);
 assert(h.code==BX_HEALTH_NEEDS_CONFIG);
 h=bx_health_from_reports("phase=wss_connected\n",NULL,NULL);
 assert(h.code==BX_HEALTH_OK);
 h=bx_health_from_reports("phase=invalid_stream_response\n",NULL,NULL);
 assert(h.code==BX_HEALTH_RELAY_STALLED);
 h=bx_health_from_reports("phase=Bearer secret:key?\n",NULL,NULL);
 assert(h.code==BX_HEALTH_UNKNOWN&&!h.phase[0]);
 assert(!bx_health_value("url=https://private.example/x\n","url",h.phase,sizeof(h.phase)));
 bx_health_write("/tmp/bx-health-test.txt",&h);
 char buf[2048];assert(bx_health_read("/tmp/bx-health-test.txt",buf,sizeof(buf)));
 assert(strstr(buf,"privacy=redacted")!=NULL);
 assert(strstr(buf,"private.example")==NULL);
 unlink("/tmp/bx-health-test.txt");
 puts("BX health protocol v1 tests passed");
 return 0;
}
