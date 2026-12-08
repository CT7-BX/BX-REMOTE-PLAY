/* BX transport instance guard v2.
 * Process-owned advisory lock: released by the kernel on crash/reboot.
 * An empty legacy marker may be reclaimed ONLY if its mtime proves it
 * predates the current boot. Otherwise fail closed to avoid two payloads.
 * All modes and the PKG installer share this one path.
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
#define BX_GUARD_MAGIC "BXLOCK2\n"
typedef struct {int fd;} BXInstanceGuard;
/* 1=acquired; 0=another v2 process holds it; -1=legacy/unknown owner;
 * -2=filesystem/clock/locking error. Never remove unknown active locks. */
static int bx_instance_acquire(BXInstanceGuard *guard,const char *path){
    int fd,existed=0;struct stat st;struct flock lock;
    if(!guard||!path)return -2;
    guard->fd=-1;
    fd=open(path,O_RDWR|O_CREAT|O_EXCL,0600);
    if(fd<0){if(errno!=EEXIST)return -2;existed=1;fd=open(path,O_RDWR);if(fd<0)return -2;}
    memset(&lock,0,sizeof(lock));lock.l_type=F_WRLCK;lock.l_whence=SEEK_SET;
    if(fcntl(fd,F_SETLK,&lock)<0){int err=errno;close(fd);return err==EACCES||err==EAGAIN?0:-2;}
    /* POSIX fcntl locks are process-wide: another payload thread in the same
     * host process could otherwise acquire the same lock. BSD flock is bound
     * to the open file description and rejects the second descriptor. */
    if(flock(fd,LOCK_EX|LOCK_NB)<0){int err=errno;close(fd);return err==EWOULDBLOCK||err==EAGAIN?0:-2;}
    /* The OpenOrbis stat layout can misreport st_size on real consoles.
     * Use the file descriptor's seek position to obtain actual file length.
     * fstat remains necessary only for the conservative legacy mtime check. */
    off_t bytes=lseek(fd,0,SEEK_END);
    if(bytes<0 || fstat(fd,&st)!=0){close(fd);return -2;}
    if(existed && bytes==0){
        /* Legacy v15 used O_EXCL and kept an EMPTY marker without any OS lock.
         * Never assume a current-boot legacy marker is stale. */
        struct timespec uptime;time_t wall=time(NULL);
        if(wall<=0||clock_gettime(CLOCK_MONOTONIC,&uptime)!=0||uptime.tv_sec<0
           ||st.st_mtime >= wall-uptime.tv_sec-2){close(fd);return -1;}
    }else if(existed){
        char magic[sizeof(BX_GUARD_MAGIC)-1];
        if(bytes!=(off_t)sizeof(magic)||lseek(fd,0,SEEK_SET)<0||
           read(fd,magic,sizeof(magic))!=(ssize_t)sizeof(magic)||
           memcmp(magic,BX_GUARD_MAGIC,sizeof(magic))!=0){close(fd);return -1;}
    }
    if(ftruncate(fd,0)!=0||lseek(fd,0,SEEK_SET)<0||
       write(fd,BX_GUARD_MAGIC,sizeof(BX_GUARD_MAGIC)-1)!=(ssize_t)(sizeof(BX_GUARD_MAGIC)-1)){
        close(fd);return -2;
    }
    guard->fd=fd;return 1;
}
/* Separate diagnostic: never overwrite the session report from another process. */
static inline void bx_instance_guard_note(int status){
    const char *phase=status==0?"already_running":status==-1?"legacy_lock_needs_restart":"guard_filesystem_error";
    FILE *f=fopen("/data/bx-rp-transport-guard.txt.tmp","w");
    if(!f)return;
    fprintf(f,"BX instance guard v2\nphase=%s\nprivate_data=none\n",phase);
    if(fclose(f)==0)(void)rename("/data/bx-rp-transport-guard.txt.tmp","/data/bx-rp-transport-guard.txt");
}
static void bx_instance_release(BXInstanceGuard *guard,const char *path){
    if(guard&&guard->fd>=0){(void)unlink(path);(void)close(guard->fd);guard->fd=-1;}
}
#endif
