/* BX standalone installer: copies only its own payload. No GoldHEN settings,
 * AutoRun, firmware changes or overwriting the existing Pair Test package. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <orbis/SysUtil.h>
#include <orbis/UserService.h>
#include "account_id.h"
#include "instance_guard.h"
#define TARGET "/data/payloads/bx-rp-transport.elf"
#define TEMP TARGET ".part"
static int install(void){
    FILE *input=NULL,*out=NULL;unsigned char bytes[4096];size_t n,total=0;int result=0;struct stat st;BXInstanceGuard guard={.fd=-1};
    /* Never replace an actively authorized transport automatically. Stop it
       locally before upgrading; the installer cannot terminate other payloads. */
    int guard_result=bx_instance_acquire(&guard,BX_GUARD_PATH);
    if(guard_result!=1){bx_instance_guard_note(guard_result);return 0;}
    (void)remove("/data/bx-rp-transport-guard.txt");
    input=fopen("/app0/bx-rp-transport.elf","rb");if(!input)goto done;
    if(fread(bytes,1,4,input)!=4||memcmp(bytes,"\x7f""ELF",4))goto done;rewind(input);
    if(mkdir("/data/payloads",0755)!=0 && (stat("/data/payloads",&st)!=0||!S_ISDIR(st.st_mode)))goto done;
    out=fopen(TEMP,"wb");if(!out)goto done;
    while((n=fread(bytes,1,sizeof(bytes),input))>0){if(total+n>8u*1024u*1024u||fwrite(bytes,1,n,out)!=n)goto done;total+=n;}
    if(ferror(input)||total<4096||fflush(out)!=0)goto done;
    if(fclose(out)!=0){out=NULL;goto done;}out=NULL;
    if(rename(TEMP,TARGET)!=0)goto done;result=1;
done:
    if(input)fclose(input);if(out)fclose(out);if(!result)remove(TEMP);
    if(result)(void)remove("/data/bx-rp-transport.stop"); /* Only while no active process can hold the guard. */
    bx_instance_release(&guard,BX_GUARD_PATH);
    memset(bytes,0,sizeof(bytes));return result;
}
static void show_account(void){
    int32_t user;uint64_t account=0;char base64[13],notice[140];
    int initialized=sceUserServiceInitialize(NULL);
    if(sceUserServiceGetInitialUser(&user)>=0 && sceUserServiceGetNpAccountId(user,&account)>=0 && account){
        bx_account_id_base64(account,base64);
        snprintf(notice,sizeof(notice),"BX Native: Account-ID local: %s (nao compartilhe publicamente).",base64);
        sceSysUtilSendSystemNotificationWithText(222,notice);
        /* Local private file only: never included in network reports. */
        {FILE *f=fopen("/user/data/bx-rp-account-id.txt","w");if(f){fprintf(f,"%s\n",base64);fclose(f);chmod("/user/data/bx-rp-account-id.txt",0600);}}
        memset(base64,0,sizeof(base64));memset(notice,0,sizeof(notice));account=0;
    }else sceSysUtilSendSystemNotificationWithText(222,"BX Native: Account-ID indisponivel. O registro exige uma conta local PS4 compativel; nenhuma conta foi alterada.");
    if(initialized>=0)sceUserServiceTerminate();
}
int main(void){
    /* Opening this separate installer is local consent to install its payload.
       It never starts it automatically, so a game need not keep the PKG open. */
    if(install())sceSysUtilSendSystemNotificationWithText(222,"BX Native: Payload atualizado (v16). Feche este app. Inicie bx-rp-transport.elf pelo LaunchPad apos copiar a configuracao privada.");
    else sceSysUtilSendSystemNotificationWithText(222,"BX Native: Falha ao instalar payload. Nao inicie o transporte; consulte o guia.");
    show_account();
    for(;;)sleep(1);
}
