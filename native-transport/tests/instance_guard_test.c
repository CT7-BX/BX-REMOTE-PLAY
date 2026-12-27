/* Host regression for the PS4 atomic directory guard and legacy migration. */
#define _POSIX_C_SOURCE 200809L
#include "../instance_guard.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <utime.h>
static void write_raw(const char *path,const char *text){
    FILE *f=fopen(path,"wb");assert(f);
    if(text)assert(fwrite(text,1,strlen(text),f)==strlen(text));
    assert(fclose(f)==0);
}
static void verify_child_blocked(const char *path){
    pid_t pid=fork();assert(pid>=0);
    if(!pid){BXInstanceGuard g={.fd=-1};int v=bx_instance_acquire(&g,path);if(v==1)bx_instance_release(&g,path);_exit(v==0?0:1);}
    int status=0;assert(waitpid(pid,&status,0)==pid);assert(WIFEXITED(status)&&WEXITSTATUS(status)==0);
}
int main(void){
    char dir[]="/tmp/bx-guard-XXXXXX",path[128];assert(mkdtemp(dir));
    assert(snprintf(path,sizeof(path),"%s/marker",dir)>0);
    BXInstanceGuard first={.fd=-1},second={.fd=-1},duplicate={.fd=-1};
    assert(bx_instance_acquire(&first,path)==1);
    assert(strcmp(bx_guard_stage,"acquired")==0);
    assert(bx_instance_acquire(&duplicate,path)==0);
    verify_child_blocked(path);
    bx_instance_release(&first,path);
    assert(bx_instance_acquire(&second,path)==1);
    bx_instance_release(&second,path);
    /* A crash leaves an empty directory. It is not reclaimed during this boot. */
    pid_t pid=fork();assert(pid>=0);
    if(!pid){BXInstanceGuard dead={.fd=-1};_exit(bx_instance_acquire(&dead,path)==1?0:1);}
    int status;assert(waitpid(pid,&status,0)==pid&&WIFEXITED(status)&&WEXITSTATUS(status)==0);
    assert(bx_instance_acquire(&first,path)==0);
    /* A directory whose mtime proves it predates this boot is recoverable. */
    struct utimbuf old={.actime=1000,.modtime=1000};
    assert(utime(path,&old)==0);
    assert(bx_instance_acquire(&first,path)==1);
    bx_instance_release(&first,path);
    /* Current-boot legacy files are never removed. */
    write_raw(path,NULL);
    assert(bx_instance_acquire(&first,path)==-1);
    assert(strcmp(bx_guard_stage,"legacy_file_current_boot")==0);
    assert(access(path,F_OK)==0);
    assert(utime(path,&old)==0);
    assert(bx_instance_acquire(&first,path)==1);
    bx_instance_release(&first,path);
    write_raw(path,"unknown-data");
    assert(bx_instance_acquire(&first,path)==-1);
    assert(strcmp(bx_guard_stage,"legacy_file_current_boot")==0);
    assert(access(path,F_OK)==0);
    assert(unlink(path)==0&&rmdir(dir)==0);
    puts("BX atomic directory guard regression passed");
    return 0;
}
