/* BX PS4 installer (health build R4). One-shot app, not a video player.
 * Install only our own ELF; no HEN or PS4 firmware changes.
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <orbis/SysUtil.h>
#include <orbis/SystemService.h>
#include <orbis/UserService.h>
#include "account_id.h"
#include "instance_guard.h"
#include "installer_core.h"
#include "health_protocol.h"
#define TARGET_DIR "/data/payloads"
#define TARGET TARGET_DIR "/bx-rp-transport.elf"
#define TEMP TARGET ".part"
#define SOURCE "/app0/bx-rp-transport.elf"
#define REPORT "/data/bx-rp-install-report.txt"
#define REPORT_TMP REPORT ".tmp"

#define AUTORUN_DIR "/data/GoldHEN"
#define AUTORUN_FILE AUTORUN_DIR "/payloads.ini"
#define AUTORUN_TEMP AUTORUN_FILE ".bx.tmp"
#define AUTORUN_ENTRY "/data/payloads/bx-rp-transport.elf = 1"
#define AUTORUN_MAX (64u * 1024u)

/* Add our payload to GoldHEN's existing [AutoRun] section without replacing
 * other entries. Write atomically; a malformed/oversized file fails closed. */
static int enable_autorun(void) {
    char data[AUTORUN_MAX + 256];
    char output[AUTORUN_MAX + 256];
    char line[256];
    FILE *in=NULL,*out=NULL;
    size_t used=0, insert_at=0, section_end=0, line_start=0;
    int in_autorun=0, found_section=0, found_entry=0, result=-1;
    struct stat st;

    if (mkdir(AUTORUN_DIR,0755)!=0 && errno!=EEXIST) return -1;
    if (stat(AUTORUN_DIR,&st)!=0 || !S_ISDIR(st.st_mode)) return -2;

    in=fopen(AUTORUN_FILE,"rb");
    if (in) {
        used=fread(data,1,AUTORUN_MAX,in);
        if (ferror(in) || used==AUTORUN_MAX) goto done;
        fclose(in); in=NULL;
    } else if (errno!=ENOENT) {
        goto done;
    }

    while(line_start<used) {
        size_t end=line_start;
        size_t len;
        while(end<used && data[end]!='\n') end++;
        len=end-line_start;
        if(len && data[line_start+len-1]=='\r') len--;
        if(len==8 && memcmp(data+line_start,"[AutoRun]",8)==0) {
            found_section=1; in_autorun=1; section_end=end<used?end+1:end;
        } else if(len && data[line_start]=='[') {
            if(in_autorun) { insert_at=line_start; in_autorun=0; }
        } else if(in_autorun && len==sizeof(AUTORUN_ENTRY)-1 &&
                  memcmp(data+line_start,AUTORUN_ENTRY,len)==0) {
            found_entry=1;
        }
        line_start=end<used?end+1:end;
    }
    if(in_autorun) insert_at=used;
    if(found_entry) { result=1; goto done; }

    if(found_section) {
        if(insert_at==0) insert_at=section_end;
        if(insert_at>used || used+sizeof(AUTORUN_ENTRY)+2>AUTORUN_MAX+256) goto done;
        memcpy(output,data,insert_at);
        size_t pos=insert_at;
        if(pos && output[pos-1]!='\n') output[pos++]='\n';
        memcpy(output+pos,AUTORUN_ENTRY,sizeof(AUTORUN_ENTRY)-1);
        pos+=sizeof(AUTORUN_ENTRY)-1; output[pos++]='\n';
        memcpy(output+pos,data+insert_at,used-insert_at); pos+=used-insert_at;
        used=pos; memcpy(data,output,used);
    } else {
        size_t pos=used;
        if(pos && data[pos-1]!='\n') data[pos++]='\n';
        memcpy(data+pos,"[AutoRun]\n",10); pos+=10;
        memcpy(data+pos,AUTORUN_ENTRY,sizeof(AUTORUN_ENTRY)-1);
        pos+=sizeof(AUTORUN_ENTRY)-1; data[pos++]='\n';
        used=pos;
    }

    out=fopen(AUTORUN_TEMP,"wb");
    if(!out) goto done;
    if(fwrite(data,1,used,out)!=used || fflush(out)!=0) goto done;
    if(fclose(out)!=0) { out=NULL; goto done; }
    out=NULL;
    if(rename(AUTORUN_TEMP,AUTORUN_FILE)!=0) goto done;
    result=1;
done:
    if(in) fclose(in);
    if(out) fclose(out);
    if(result!=1) remove(AUTORUN_TEMP);
    memset(data,0,sizeof(data)); memset(output,0,sizeof(output)); memset(line,0,sizeof(line));
    return result;
}
static void install_report(BXInstallResult result, int autorun){
    FILE *f=fopen(REPORT_TMP,"wb");
    if(!f)return;
    fprintf(f,"BX Native installer R5\\nversion=0.05\\nstatus=%s\\nstatus_code=%d\\nos_error=%d\\nbytes=%zu\\nautorun_status=%s\\nprivate_data=none\\n",
        bx_install_reason(result.status),(int)result.status,result.os_error,result.bytes,
        autorun==1?"enabled":autorun==0?"not_attempted":"failed");
    if(fclose(f)==0)(void)rename(REPORT_TMP,REPORT);
}
static BXInstallResult install(void){
    BXInstallResult result={BX_INSTALL_LOCK_IO,0,0};
    BXInstanceGuard guard={.fd=-1};
    int g=bx_instance_acquire(&guard,BX_GUARD_PATH);
    if(g!=1){
        bx_instance_guard_note(g);
        result.status=g==0?BX_INSTALL_LOCK_ACTIVE:g==-1?BX_INSTALL_LOCK_LEGACY:BX_INSTALL_LOCK_IO;
        return result;
    }
    (void)remove("/data/bx-rp-transport-guard.txt");
    if(mkdir(TARGET_DIR,0755)!=0 && errno!=EEXIST){
        result.status=BX_INSTALL_DIR;result.os_error=errno;
    }else{
        /* Keeps old working ELF intact if source, copy, or rename fails. */
        result=bx_copy_payload(SOURCE,TARGET,TEMP,16u*1024u*1024u);
        if(result.status==BX_INSTALL_OK) (void)remove("/data/bx-rp-transport.stop");
    }
    bx_instance_release(&guard,BX_GUARD_PATH);
    return result;
}
/* Read only bounded, whitelisted fields. No credentials or full logs leave /data. */
static void diagnose(void){
 char transport[2048]={0},guard[512]={0},install_log[512]={0};
 (void)bx_health_read("/data/bx-rp-transport-report.txt",transport,sizeof(transport));
 (void)bx_health_read("/data/bx-rp-transport-guard.txt",guard,sizeof(guard));
 (void)bx_health_read(REPORT,install_log,sizeof(install_log));
 BXHealth health=bx_health_from_reports(transport,guard,install_log);
 bx_health_write("/data/bx-rp-health-report.txt",&health);
 memset(transport,0,sizeof(transport));
 memset(guard,0,sizeof(guard));
 memset(install_log,0,sizeof(install_log));
}
static void show_account(void){
    int32_t user;uint64_t account=0;char base64[13],notice[140];
    int initialized=sceUserServiceInitialize(NULL);
    if(sceUserServiceGetInitialUser(&user)>=0 && sceUserServiceGetNpAccountId(user,&account)>=0 && account){
        bx_account_id_base64(account,base64);
        snprintf(notice,sizeof(notice),"BX Native: Account-ID local: %s. Nunca compartilhe em publico.",base64);
        sceSysUtilSendSystemNotificationWithText(222,notice);
        {FILE *f=fopen("/user/data/bx-rp-account-id.txt","w");if(f){fprintf(f,"%s\n",base64);fclose(f);chmod("/user/data/bx-rp-account-id.txt",0600);}}
        memset(base64,0,sizeof(base64));memset(notice,0,sizeof(notice));account=0;
    }else sceSysUtilSendSystemNotificationWithText(222,"BX Native: Account-ID indisponivel; nenhuma conta foi alterada.");
    if(initialized>=0)sceUserServiceTerminate();
}
int main(void){
    BXInstallResult result=install();
    int autorun=0;
    if(result.status==BX_INSTALL_OK) autorun=enable_autorun();
    install_report(result,autorun);
    diagnose();
    char notice[240];
    if(result.status==BX_INSTALL_OK){
        if(autorun==1)
            sceSysUtilSendSystemNotificationWithText(222,"BX Native R5: ELF instalado e AutoRun configurado. Feche o PKG; o agente inicia apos ativar GoldHEN.");
        else
            sceSysUtilSendSystemNotificationWithText(222,"BX Native R5: ELF instalado, mas AutoRun falhou. Inicie pelo LaunchPad e veja /data/bx-rp-install-report.txt.");
        show_account();
    }else{
        snprintf(notice,sizeof(notice),"BX Native R5: FALHA na instalacao (codigo %d, %s). Veja /data/bx-rp-health-report.txt",
                 (int)result.status,bx_install_reason(result.status));
        sceSysUtilSendSystemNotificationWithText(222,notice);
        if(result.status==BX_INSTALL_LOCK_ACTIVE)
            sceSysUtilSendSystemNotificationWithText(222,"BX Native: Servico ainda ativo. Nao atualize o ELF em uso. Feche o servico primeiro.");
        if(result.status==BX_INSTALL_LOCK_LEGACY)
            sceSysUtilSendSystemNotificationWithText(222,"BX Native: Marcador antigo. Reinicie o PS4 antes de tentar. Nao apague dados de registro.");
    }
    /* The former for(;;) sleep(1) left the user looking at a black screen.
     * Gracefully leave the one-shot installer and return to the PS4 shell.
     * If the PS4 API refuses the exit, leave a system notification and let
     * the user close the app with the PS button; never run install twice. */
    sleep(4);
    if(sceSystemServiceLoadExec("exit",NULL)<0)
        sceSysUtilSendSystemNotificationWithText(222,"BX Native: Pressione PS e feche o instalador. Nao e necessario mante-lo aberto.");
    for(;;)sleep(1);
}
