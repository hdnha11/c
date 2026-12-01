/*
 * poll.c - wait 2.5 seconds for data to be ready to read from standard input
 */

#include <poll.h>
#include <stdio.h>

int main(void) {
  struct pollfd pfds[] = {
      {
          .fd = 0,          // Standard input
          .events = POLLIN, // Tell me when ready to read
      },
  };

  printf("Hit RETURN or wait 2.5 seconds for timeout\n");

  int num_events = poll(pfds, 1, 2500);
  if (num_events == -1) {
    perror("poll");
    return 1;
  } else if (num_events == 0) {
    printf("Poll timed out!\n");
  } else {
    int pollin_happened = pfds[0].revents & POLLIN;
    if (pollin_happened) {
      printf("File descriptor %d is ready to read\n", pfds[0].fd);
    } else {
      printf("Unexpected event occurred: %d\n", pfds[0].revents);
    }
  }

  return 0;
}
