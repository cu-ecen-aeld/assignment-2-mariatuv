#include <fcntl.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <syslog.h>

int main(int argc, char *argv[]) {
  openlog(NULL, 0, LOG_USER);
  if (argc != 3) {
    syslog(LOG_ERR, "Invalid number of arguments. Got: %d, expected: 2",
           argc - 1);
    return 1;
  }

  int fd = open(argv[1], O_WRONLY | O_CREAT, 0644);
  if (fd < 0) {
    syslog(LOG_ERR, "Can't open file %s", argv[1]);
    return 1;
  }

  int ret = write(fd, argv[2], strlen(argv[2]));
  if (ret < 0) {
    syslog(LOG_ERR, "Can't write %s to %s", argv[2], argv[1]);
  }

  syslog(LOG_ERR, "Writing %s to %s", argv[2], argv[1]);
  return 0;
}