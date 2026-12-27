/* BX transport instance guard v4.
 * Uses atomic mkdir/rmdir rather than advisory file locks. Some PS4 /data
 * filesystem combinations may reject flock/fcntl even though regular file
 * I/O works. A directory created atomically is the ownership token.
 *
 * Legacy regular-file markers from older versions are reclaimed only when
 * their mtime proves they predate the current boot. Unknown/current-boot
 * markers fail closed. Never remove a lock created during this boot.
 */
#ifndef BX_INSTANCE_GUARD_H
#define BX_INSTANCE_GUARD_H
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#define BX_GUARD_PATH "/data/bx-rp-transport.running"
#define BX_GUARD_MAGIC "BXLOCK4\\n"
#define BX_GUARD_MAGIC_V2 "BXLOCK2\\n"
typedef struct {int fd;} BXInstanceGuard;
static const char *bx_guard_stage = "not_started";
static int bx_guard_errno = 0;
static void bx_guard_set_error(const char *stage,int error){
    bx_guard_stage=stage;
    bx_guard_errno=error;
}
/* Returns 1 acquired, 0 an existing directory lock, -1 legacy/unknown
 * marker, and -2 an OS/clock error. */
static int bx_instance_acquire(BXInstanceGuard *guard,const char *path){
    struct stat st;
    time_t wall,boot_time;
    struct timespec uptime;
    if(!guard||!path){bx_guard_set_error("invalid_argument",EINVAL);return -2;}
    guard->fd=-1;
    bx_guard_set_error("mkdir_lock",0);
    if(mkdir(path,0700)==0){
        guard->fd=1;
        bx_guard_set_error("acquired",0);
        return 1;
    }
    if(errno!=EEXIST){bx_guard_set_error("mkdir_lock",errno);return -2;}

    bx_guard_set_error("inspect_existing",0);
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
        /* A previous-boot lock directory can be removed only when empty. */
        bx_guard_set_error("remove_previous_boot_directory",0);
        if(rmdir(path)!=0){bx_guard_set_error("remove_previous_boot_directory",errno);return -1;}
    }else if(S_ISREG(st.st_mode)){
        /* v15/v16/v2 used regular-file markers. Current-boot files may belong
         * to an active legacy process; do not unlink them. */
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
    fprintf(f,"BX instance guard v4\\nphase=%s\\nstage=%s\\nos_error=%d\\nprivate_data=none\\n",
        phase,bx_guard_stage?bx_guard_stage:"unknown",bx_guard_errno);
    if(fclose(f)==0)(void)rename("/data/bx-rp-transport-guard.txt.tmp","/data/bx-rp-transport-guard.txt");
}
static void bx_instance_release(BXInstanceGuard *guard,const char *path){
    if(guard&&guard->fd>=0){
        /* rmdir is the atomic release. Only the owner removes its empty dir. */
        if(rmdir(path)!=0){bx_guard_set_error("release_rmdir",errno);return;}
        guard->fd=-1;
        bx_guard_set_error("released",0);
    }
}
#endif
