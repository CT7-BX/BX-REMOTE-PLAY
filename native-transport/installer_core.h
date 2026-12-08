/* Standalone atomic installer with explicit, private-data-free failure codes.
 * Source and destination are supplied by the caller for host regression tests.
 * Never overwrite the previously installed payload unless the entire ELF
 * has been copied, flushed and closed successfully.
 */
#ifndef BX_INSTALL_CORE_H
#define BX_INSTALL_CORE_H
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
typedef enum {
    BX_INSTALL_OK=0,
    BX_INSTALL_SOURCE_MISSING=1,
    BX_INSTALL_BAD_ELF=2,
    BX_INSTALL_COPY_TOO_LARGE=3,
    BX_INSTALL_TEMP_OPEN=4,
    BX_INSTALL_COPY_IO=5,
    BX_INSTALL_RENAME=6,
    BX_INSTALL_DIR=7,
    BX_INSTALL_LOCK_ACTIVE=8,
    BX_INSTALL_LOCK_LEGACY=9,
    BX_INSTALL_LOCK_IO=10
} BXInstallStatus;
typedef struct {BXInstallStatus status;int os_error;size_t bytes;} BXInstallResult;
static BXInstallResult bx_copy_payload(const char *source,const char *dest,const char *temp,size_t limit){
    BXInstallResult out={BX_INSTALL_SOURCE_MISSING,0,0};
    FILE *in=NULL,*f=NULL;
    unsigned char buf[4096],magic[4];
    size_t n;
    if(!source||!dest||!temp||!limit){out.status=BX_INSTALL_COPY_IO;return out;}
    in=fopen(source,"rb");
    if(!in){out.os_error=errno;goto done;}
    out.status=BX_INSTALL_BAD_ELF;
    if(fread(magic,1,4,in)!=4 || memcmp(magic,"\x7f""ELF",4)!=0)goto done;
    if(fseek(in,0,SEEK_SET)!=0){out.status=BX_INSTALL_COPY_IO;out.os_error=errno;goto done;}
    out.status=BX_INSTALL_TEMP_OPEN;
    f=fopen(temp,"wb");
    if(!f){out.os_error=errno;goto done;}
    out.status=BX_INSTALL_COPY_IO;
    while((n=fread(buf,1,sizeof(buf),in))>0){
        if(n>limit-out.bytes){out.status=BX_INSTALL_COPY_TOO_LARGE;goto done;}
        if(fwrite(buf,1,n,f)!=n){out.os_error=errno;goto done;}
        out.bytes+=n;
    }
    if(ferror(in)){out.os_error=errno;goto done;}
    if(out.bytes<4096){out.status=BX_INSTALL_BAD_ELF;goto done;}
    if(fflush(f)!=0){out.os_error=errno;goto done;}
    if(fclose(f)!=0){f=NULL;out.os_error=errno;goto done;}f=NULL;
    out.status=BX_INSTALL_RENAME;
    if(rename(temp,dest)!=0){out.os_error=errno;goto done;}
    out.status=BX_INSTALL_OK;
done:
    if(f){if(fclose(f)!=0&&out.status==BX_INSTALL_OK){out.status=BX_INSTALL_COPY_IO;out.os_error=errno;}}
    if(in)fclose(in);
    if(out.status!=BX_INSTALL_OK)remove(temp);
    memset(buf,0,sizeof(buf));memset(magic,0,sizeof(magic));
    return out;
}
static const char *bx_install_reason(BXInstallStatus status){
    switch(status){
        case BX_INSTALL_OK:return "installed";
        case BX_INSTALL_SOURCE_MISSING:return "payload_missing_in_pkg";
        case BX_INSTALL_BAD_ELF:return "payload_invalid_or_incomplete";
        case BX_INSTALL_COPY_TOO_LARGE:return "payload_over_size_limit";
        case BX_INSTALL_TEMP_OPEN:return "temporary_file_unavailable";
        case BX_INSTALL_COPY_IO:return "copy_or_sync_failed";
        case BX_INSTALL_RENAME:return "atomic_rename_failed";
        case BX_INSTALL_DIR:return "payload_directory_unavailable";
        case BX_INSTALL_LOCK_ACTIVE:return "transport_already_running";
        case BX_INSTALL_LOCK_LEGACY:return "legacy_lock_needs_restart";
        case BX_INSTALL_LOCK_IO:return "transport_lock_filesystem_error";
    }
    return "unknown";
}
#endif
