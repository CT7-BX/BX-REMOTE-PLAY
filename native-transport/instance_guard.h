/* BX transport instance guard v4.
 * Atomic mkdir/rmdir avoids advisory file-lock syscalls that may fail on
 * particular PS4 /data filesystem implementations. This path is shared by the installer and both transport launch modes.
 * Old regular-file markers are removed only when their mtime proves they
 * predate this boot. Current-boot and unknown markers fail closed.
 */
#ifndef BX_INSTANCE_GUARD_H
#define BX_INSTANCE_GUARD_H
#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#define BX_GUARD_PATH "/data/bx-rp-transport.running"
typedef struct {int fd;} BXInstanceGuard;
static const char *bx_guard_stage = "not_started";
static int bx_guard_errno = 0;
static void bx_guard_set_error(const char *stage,int error){
    bx_guard_stage=stage;
    bx_guard_errno=error;
}
/* 1=acquired, 0=directory lock exists, -1=legacy/unknown marker,
 * -2=filesystem or clock error. */
static int bx_instance_acquire(BXInstanceGuard *guard,const char *path){
    struct stat st;
    struct timespec uptime;
    time_t wall,boot_time;
    if(!guard||!path){bx_guard_set_error("invalid_argument",EINVAL);return -2;}
    guard->fd=-1;
    bx_guard_set_error("mkdir_lock",0);
    if(mkdir(path,0700)==0){
        guard->fd=1;
        bx_guard_set_error("acquired",0);
        return 1;
    }
    if(errno!=EEXIST){bx_guard_set_error("mkdir_lock",errno);return -2;}
    bx_guard_set_error("lstat",0);
    if(lstat(path,&st)!=0){bx_guard_set_error("lstat",errno);return -2;}
    wall=time(NULL);
    if(wall<=0){bx_guard_set_error("wall_clock",errno?errno:EIO);return -2;}
    if(clock_gettime(CLOCK_MONOTONIC,&uptime)!=0){
        bx_guard_set_error("monotonic_clock",errno);return -2;
    }
    if(uptime.tv_sec<0){bx_guard_set_error("invalid_uptime",EINVAL);return -2;}
    boot_time=wall-(time_t)uptime.tv_sec-2;
    if(S_ISDIR(st.st_mode)){
        if(st.st_mtime>=boot_time){
            bx_guard_set_error("lock_directory_present",0);
            return 0;
        }
        bx_guard_set_error("remove_previous_boot_directory",0);
        if(rmdir(path)!=0){bx_guard_set_error("remove_previous_boot_directory",errno);return -1;}
    }else if(S_ISREG(st.st_mode)){
        if(st.st_mtime>=boot_time){
            bx_guard_set_error("legacy_file_current_boot",0);
            return -1;
        }
        bx_guard_set_error("remove_previous_boot_file",0);
        if(unlink(path)!=0){bx_guard_set_error("remove_previous_boot_file",errno);return -1;}
    }else{
        bx_guard_set_error("unknown_marker_type",0);
        return -1;
    }
    bx_guard_set_error("mkdir_after_recovery",0);
    if(mkdir(path,0700)!=0){
        int e=errno;
        bx_guard_set_error("mkdir_after_recovery",e);
        return e==EEXIST?0:-2;
    }
    guard->fd=1;
    bx_guard_set_error("acquired",0);
    return 1;
}
static inline void bx_instance_guard_note(int status){
    const char *phase=status==0?"already_running":status==-1?"legacy_or_unknown_marker":"guard_filesystem_error";
    FILE *f=fopen("/data/bx-rp-transport-guard.txt.tmp","w");
    if(!f)return;
    fprintf(f,"BX instance guard v4\nphase=%s\nstage=%s\nos_error=%d\nprivate_data=none\n",
        phase,bx_guard_stage?bx_guard_stage:"unknown",bx_guard_errno);
    if(fclose(f)==0)(void)rename("/data/bx-rp-transport-guard.txt.tmp","/data/bx-rp-transport-guard.txt");
}
static void bx_instance_release(BXInstanceGuard *guard,const char *path){
    if(guard&&guard->fd>=0){
        if(rmdir(path)!=0){bx_guard_set_error("release_rmdir",errno);return;}
        guard->fd=-1;
        bx_guard_set_error("released",0);
    }
}
#endif
