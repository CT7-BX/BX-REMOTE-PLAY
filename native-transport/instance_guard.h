/* BX transport instance guard v3.
 * One BSD flock lock per open-file description. The previous implementation
 * combined fcntl and flock, making an unsupported/failed first lock syscall
 * indistinguishable from every other filesystem failure on the PS4.
 * The guard now records the exact failing stage and errno, without exposing
 * account data or changing/removing an unknown marker.
 */
#ifndef BX_INSTANCE_GUARD_H
#define BX_INSTANCE_GUARD_H
#include <errno.h>
#include <fcntl.h>
#include <sys/file.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#define BX_GUARD_PATH "/data/bx-rp-transport.running"
#define BX_GUARD_MAGIC "BXLOCK3\n"
#define BX_GUARD_MAGIC_V2 "BXLOCK2\n"
typedef struct {int fd;} BXInstanceGuard;
static const char *bx_guard_stage = "not_started";
static int bx_guard_errno = 0;
static void bx_guard_set_error(const char *stage,int error){
    bx_guard_stage=stage;
    bx_guard_errno=error;
}
/* 1=acquired; 0=another process holds it; -1=legacy/unknown owner;
 * -2=system call/clock error. Unknown markers are never deleted. */
static int bx_instance_acquire(BXInstanceGuard *guard,const char *path){
    int fd,existed=0,saved_errno=0;
    struct stat st;
    if(!guard||!path){bx_guard_set_error("invalid_argument",EINVAL);return -2;}
    guard->fd=-1;
    bx_guard_set_error("open_create",0);
    fd=open(path,O_RDWR|O_CREAT|O_EXCL,0600);
    if(fd<0){
        saved_errno=errno;
        if(saved_errno!=EEXIST){bx_guard_set_error("open_create",saved_errno);return -2;}
        existed=1;
        bx_guard_set_error("open_existing",0);
        fd=open(path,O_RDWR);
        if(fd<0){bx_guard_set_error("open_existing",errno);return -2;}
    }
    bx_guard_set_error("flock",0);
    if(flock(fd,LOCK_EX|LOCK_NB)<0){
        saved_errno=errno;close(fd);
        if(saved_errno==EWOULDBLOCK||saved_errno==EAGAIN){
            bx_guard_set_error("lock_busy",saved_errno);return 0;
        }
        bx_guard_set_error("flock",saved_errno);return -2;
    }
    bx_guard_set_error("seek_end",0);
    off_t bytes=lseek(fd,0,SEEK_END);
    if(bytes<0){saved_errno=errno;close(fd);bx_guard_set_error("seek_end",saved_errno);return -2;}
    bx_guard_set_error("fstat",0);
    if(fstat(fd,&st)!=0){saved_errno=errno;close(fd);bx_guard_set_error("fstat",saved_errno);return -2;}
    if(existed&&bytes==0){
        struct timespec uptime;
        time_t wall=time(NULL);
        if(wall<=0){close(fd);bx_guard_set_error("wall_clock",errno?errno:EIO);return -2;}
        if(clock_gettime(CLOCK_MONOTONIC,&uptime)!=0){saved_errno=errno;close(fd);bx_guard_set_error("monotonic_clock",saved_errno);return -2;}
        if(uptime.tv_sec<0){close(fd);bx_guard_set_error("invalid_uptime",EINVAL);return -2;}
        if(st.st_mtime>=wall-uptime.tv_sec-2){
            close(fd);bx_guard_set_error("legacy_marker",0);return -1;
        }
    }else if(existed){
        char magic[sizeof(BX_GUARD_MAGIC)-1];
        bx_guard_set_error("validate_marker",0);
        if(bytes!=(off_t)sizeof(magic)||lseek(fd,0,SEEK_SET)<0||
           read(fd,magic,sizeof(magic))!=(ssize_t)sizeof(magic)||
           (memcmp(magic,BX_GUARD_MAGIC,sizeof(magic))!=0&&memcmp(magic,BX_GUARD_MAGIC_V2,sizeof(magic))!=0)){
            saved_errno=errno;close(fd);
            bx_guard_set_error("unknown_marker",saved_errno);return -1;
        }
    }
    bx_guard_set_error("truncate_marker",0);
    if(ftruncate(fd,0)!=0){saved_errno=errno;close(fd);bx_guard_set_error("truncate_marker",saved_errno);return -2;}
    bx_guard_set_error("seek_marker",0);
    if(lseek(fd,0,SEEK_SET)<0){saved_errno=errno;close(fd);bx_guard_set_error("seek_marker",saved_errno);return -2;}
    bx_guard_set_error("write_marker",0);
    if(write(fd,BX_GUARD_MAGIC,sizeof(BX_GUARD_MAGIC)-1)!=(ssize_t)(sizeof(BX_GUARD_MAGIC)-1)){
        saved_errno=errno?errno:EIO;close(fd);bx_guard_set_error("write_marker",saved_errno);return -2;
    }
    guard->fd=fd;
    bx_guard_set_error("acquired",0);
    return 1;
}
static inline void bx_instance_guard_note(int status){
    const char *phase=status==0?"already_running":status==-1?"legacy_or_unknown_marker":"guard_filesystem_error";
    FILE *f=fopen("/data/bx-rp-transport-guard.txt.tmp","w");
    if(!f)return;
    fprintf(f,"BX instance guard v3\nphase=%s\nstage=%s\nos_error=%d\nprivate_data=none\n",
        phase,bx_guard_stage?bx_guard_stage:"unknown",bx_guard_errno);
    if(fclose(f)==0)(void)rename("/data/bx-rp-transport-guard.txt.tmp","/data/bx-rp-transport-guard.txt");
}
static void bx_instance_release(BXInstanceGuard *guard,const char *path){
    (void)path;
    /* Keep the marker inode permanently: unlinking a locked pathname lets a
     * second process create and lock a different inode (split-brain race). */
    if(guard&&guard->fd>=0){
        (void)flock(guard->fd,LOCK_UN);
        (void)close(guard->fd);
        guard->fd=-1;
    }
}
#endif
