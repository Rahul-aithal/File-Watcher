// #include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/inotify.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <watch-dir>\n", argv[0]);
    return -1;
  }

  int fd = inotify_init();
  char *watch_dir = argv[1];

  if (fd < 0) {
    perror("inotify_init");
    return -1;
  }

  inotify_add_watch(fd, watch_dir, IN_CLOSE_WRITE | IN_DELETE);
  printf("I am Watching %s\n", watch_dir);

  if (fd < 0) {
    perror("inotify_add_watch");
    return -1;
  }

  char buff[4096];

  while (1) {

    ssize_t len = read(fd, buff, sizeof(buff));

    if (len < 0) {
      perror("Error in reading");
      return -1;
    }
    for (int i = 0; i < len;) {
      struct inotify_event *event = (struct inotify_event *)&buff[i];

      printf("%s : %s\n",
             (event->mask & IN_CLOSE_WRITE) == 0 ? "Deleted" : "Created",
             event->name);

      i = sizeof(struct inotify_event) + event->len;
    }
  }

  return 0;
}
