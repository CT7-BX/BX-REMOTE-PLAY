/* BX-REMOTE-PLAY health protocol v1.
 * Whitelist-only diagnostics: never echo credentials, logs or arbitrary text.
 * Each action is scoped to known recovery advice; no unbounded "auto repair".
 */
#ifndef BX_HEALTH_H
#define BX_HEALTH_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef enum {
 BX_HEALTH_OK=0,
 BX_HEALTH_NEEDS_CONFIG,
 BX_HEALTH_ALREADY_RUNNING,
 BX_HEALTH_LEGACY_LOCK,
 BX_HEALTH_NETWORK_RETRY,
 BX_HEALTH_RELAY_STALLED,
 BX_HEALTH_INSTALL_FAILED,
 BX_HEALTH_VIDEO_NOT_RECEIVED,
 BX_HEALTH_INSTALLED_PENDING_START,
 BX_HEALTH_UNKNOWN
} BXHealthCode;
typedef struct {
 BXHealthCode code;
 char phase[48];
 char build[24];
 char guard_stage[32];
 int guard_errno;
 int error_code;
 int installation_status;
 int has_report;
} BXHealth;
static int bx_health_safe_token(char c){
 return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-';
}
/* Parse a single bounded diagnostic field. Reject any characters that might
 * carry private data; never copy an arbitrary logfile line to an output. */
static int bx_health_value(const char *buf,const char *field,char *out,size_t cap){
 const char *p=buf;size_t n=strlen(field);
 if(!out||cap<2)return 0;
 while(p&&*p){const char *end=strchr(p,'\n');size_t len=end?(size_t)(end-p):strlen(p);
  if(len>n+1&&!memcmp(p,field,n)&&p[n]=='='){
   size_t v=len-n-1; if(v>=cap)return 0;
   for(size_t i=0;i<v;i++)if(!bx_health_safe_token(p[n+1+i]))return 0;
   memcpy(out,p+n+1,v);out[v]=0;return 1;
  }
  p=end?end+1:NULL;
 }
 return 0;
}
static int bx_health_read(const char *path,char *buf,size_t cap){
 FILE *f;size_t n;
 if(!path||!buf||cap<64)return 0;
 f=fopen(path,"rb");if(!f)return 0;
 n=fread(buf,1,cap-1,f);
 if(ferror(f)||(!feof(f)&&n==cap-1)){fclose(f);return 0;}
 fclose(f);buf[n]=0;return 1;
}
static BXHealth bx_health_from_reports(const char *transport,const char *guard,const char *install){
 BXHealth h={.code=BX_HEALTH_UNKNOWN,.installation_status=-1};
 char temp[32],status[48];
 if(install&&bx_health_value(install,"guard_stage",h.guard_stage,sizeof(h.guard_stage))) {\n   if(bx_health_value(install,"guard_errno",temp,sizeof(temp)))h.guard_errno=atoi(temp);\n }\n if(guard&&bx_health_value(guard,"stage",h.guard_stage,sizeof(h.guard_stage))) {\n   if(bx_health_value(guard,"os_error",temp,sizeof(temp)))h.guard_errno=atoi(temp);\n }\n if(install&&bx_health_value(install,"status",status,sizeof(status))){\n   if(strcmp(status,"never_started")){
     if(bx_health_value(install,"status_code",temp,sizeof(temp)))h.installation_status=atoi(temp);
     h.code=!strcmp(status,"installed")?BX_HEALTH_INSTALLED_PENDING_START:BX_HEALTH_INSTALL_FAILED;
     /* A successful installation does not prove a stream is active.
      * Avoid reporting obsolete state from a previous ELF log. */
     return h;
   }
 }
 if(guard&&bx_health_value(guard,"phase",temp,sizeof(temp))){\n   if(!strcmp(temp,"already_running")){h.code=BX_HEALTH_ALREADY_RUNNING;return h;}
   if(!strcmp(temp,"legacy_lock_needs_restart")||!strcmp(temp,"legacy_or_unknown_marker")){h.code=BX_HEALTH_LEGACY_LOCK;return h;}
   if(!strcmp(temp,"guard_filesystem_error")){h.code=BX_HEALTH_INSTALL_FAILED;return h;}
 }
 if(!transport||!bx_health_value(transport,"phase",h.phase,sizeof(h.phase)))return h;
 h.has_report=1;
 (void)bx_health_value(transport,"build",h.build,sizeof(h.build));
 if(bx_health_value(transport,"error_code",temp,sizeof(temp)))h.error_code=atoi(temp);
 if(!strcmp(h.phase,"session_active")||!strcmp(h.phase,"wss_connected")||!strcmp(h.phase,"relay_idle"))h.code=BX_HEALTH_OK;
 else if(!strcmp(h.phase,"configuration_required"))h.code=BX_HEALTH_NEEDS_CONFIG;
 else if(!strcmp(h.phase,"already_running_or_stale_lock"))h.code=BX_HEALTH_LEGACY_LOCK;
 else if(!strcmp(h.phase,"wss_connect_retry")||!strcmp(h.phase,"network_retry")||!strcmp(h.phase,"wss_disconnected"))h.code=BX_HEALTH_NETWORK_RETRY;
 else if(!strcmp(h.phase,"stream_ack_timeout")||!strcmp(h.phase,"invalid_stream_response")||!strcmp(h.phase,"bridge_backpressure"))h.code=BX_HEALTH_RELAY_STALLED;
 return h;
}
static const char *bx_health_action(BXHealthCode code){
 switch(code){
 case BX_HEALTH_OK:return "service_online_or_waiting_for_session";
 case BX_HEALTH_NEEDS_CONFIG:return "verify_private_config_locally_do_not_share";
 case BX_HEALTH_ALREADY_RUNNING:return "do_not_restart_duplicate_check_existing_service";
 case BX_HEALTH_LEGACY_LOCK:return "restart_ps4_and_check_legacy_marker";
 case BX_HEALTH_NETWORK_RETRY:return "check_ps4_network_and_relay";
 case BX_HEALTH_RELAY_STALLED:return "stop_session_then_restart_once_collect_report";
 case BX_HEALTH_INSTALL_FAILED:return "check_installer_report_do_not_delete_registration";
 case BX_HEALTH_VIDEO_NOT_RECEIVED:return "check_browser_decoder_and_transport";
 case BX_HEALTH_INSTALLED_PENDING_START:return "launch_installed_payload_once_then_check_transport";
 default:return "collect_new_report_without_credentials";
 }
}
static void bx_health_write(const char *path,const BXHealth *h){
 FILE *f;
 if(!path||!h)return;
 f=fopen(path,"wb");if(!f)return;
 fprintf(f,"BX health protocol v1\ncode=%d\naction=%s\n",h->code,bx_health_action(h->code));
 if(h->phase[0])fprintf(f,"phase=%s\n",h->phase);
 if(h->build[0])fprintf(f,"build=%s\n",h->build);
 fprintf(f,"install_status=%d\nprivacy=redacted\nauto_fix=only_safe_temp_cleanup\n",h->installation_status);
 fclose(f);
}
#endif
