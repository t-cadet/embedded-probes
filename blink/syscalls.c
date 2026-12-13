/* Minimal newlib system calls for a bare-metal target with no OS and no files.
 *
 * The C library's stdio calls these. Defining them here replaces the
 * "not implemented" stubs from nosys.specs, so the linker no longer warns.
 * To make printf() print over a UART later, implement _write() below. */

#include <errno.h>
#include <sys/types.h>

int _close(int fd) { (void)fd; errno = EBADF; return -1; }

off_t _lseek(int fd, off_t offset, int whence) {
  (void)fd; (void)offset; (void)whence;
  errno = ESPIPE;
  return -1;
}

int _read(int fd, char *buf, int len) {
  (void)fd; (void)buf; (void)len;
  errno = EBADF;
  return -1;
}

int _write(int fd, const char *buf, int len) {
  (void)fd; (void)buf; (void)len;
  errno = EBADF;
  return -1;
}
