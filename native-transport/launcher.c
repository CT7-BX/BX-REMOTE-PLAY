/* BX PS4 installer (health build R5). One-shot app, not a video player.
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
static void install_report(BXInstallResult result){
    FILE *f=fopen(REPORT_TMP,"wb");
    if(!f)return;
    fprintf(f,"BX Native installer R5\\nversion=0.05\\nstatus=%s\\nstatus_code=%d\\nos_error=%d\\nbytes=%zu\\nguard_stage=%s\\nguard_errno=%d\\nprivate_data=none\\n",
        bx_install_reason(result.status),(int)result.status,result.os_error,result.bytes,
        bx_guard_stage?bx_guard_stage:"unknown",bx_guard_errno);
    if(fclose(f)==0)(void)rename(REPORT_TMP,REPORT);
}
static BXInstallResult install(void){
    BXInstallResult result={BX_INSTALL_LOCK_IO,0,0};
    BXInstanceGuard guard={.fd=-1};
    int g=bx_instance_acquire(&guard,BX_GUARD_PATH);
    if(g!=1){
        bx_instance_guard_note(g);
        result.status=g==0?BX_INSTALL_LOCK_ACTIVE:g==-1?BX_INSTALL_LOCK_LEGACY:BX_INSTALL_LOCK_IO;
        install_report(result);return result;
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
    install_report(result);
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
    diagnose();
    char notice[240];
    if(result.status==BX_INSTALL_OK){
        sceSysUtilSendSystemNotificationWithText(222,"BX Native R5: Instalacao concluida (stream v16). Feche o instalador e inicie o ELF pelo LaunchPad.");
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
