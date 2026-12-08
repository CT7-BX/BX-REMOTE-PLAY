/* Host regression tests for the PS4 installer's atomic copy and status. */
#define _POSIX_C_SOURCE 200809L
#include "../installer_core.h"
#include <assert.h>
#include <stdlib.h>
#include <sys/stat.h>
static void write_file(const char *path,int valid,size_t size){
    FILE *f=fopen(path,"wb");assert(f);
    for(size_t i=0;i<size;i++){
        unsigned char b=(valid&&i<4)?(const unsigned char[]){0x7f,'E','L','F'}[i]:(unsigned char)(i%251);
        assert(fwrite(&b,1,1,f)==1);
    }
    assert(fclose(f)==0);
}
static long get_size(const char *path){
    FILE *f=fopen(path,"rb");assert(f);assert(fseek(f,0,SEEK_END)==0);
    long n=ftell(f);assert(fclose(f)==0);return n;
}
int main(void){
    char root[]="/tmp/bx-installer-XXXXXX",src[160],dst[160],tmp[160],missing[160],dir[160];
    assert(mkdtemp(root));
    snprintf(src,sizeof(src),"%s/in.elf",root);
    snprintf(dst,sizeof(dst),"%s/current.elf",root);
    snprintf(tmp,sizeof(tmp),"%s/current.part",root);
    snprintf(missing,sizeof(missing),"%s/not-found",root);
    snprintf(dir,sizeof(dir),"%s/folder",root);
    write_file(src,1,8192);
    BXInstallResult x=bx_copy_payload(src,dst,tmp,16384);
    assert(x.status==BX_INSTALL_OK&&x.bytes==8192&&get_size(dst)==8192);
    assert(access(tmp,F_OK)!=0);
    x=bx_copy_payload(missing,dst,tmp,16384);
    assert(x.status==BX_INSTALL_SOURCE_MISSING&&get_size(dst)==8192);
    write_file(src,0,8192);
    x=bx_copy_payload(src,dst,tmp,16384);
    assert(x.status==BX_INSTALL_BAD_ELF&&get_size(dst)==8192);
    write_file(src,1,8192);
    x=bx_copy_payload(src,dst,tmp,4096);
    assert(x.status==BX_INSTALL_COPY_TOO_LARGE&&get_size(dst)==8192);
    assert(access(tmp,F_OK)!=0);
    assert(mkdir(dir,0700)==0);
    x=bx_copy_payload(src,dir,tmp,16384);
    assert(x.status==BX_INSTALL_RENAME&&get_size(dst)==8192&&access(tmp,F_OK)!=0);
    assert(strcmp(bx_install_reason(BX_INSTALL_LOCK_LEGACY),"legacy_lock_needs_restart")==0);
    assert(unlink(src)==0&&unlink(dst)==0&&rmdir(dir)==0&&rmdir(root)==0);
    puts("BX installer copy and failure diagnostics passed");
    return 0;
}
