#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <poll.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <stdio.h>

#define ERROR_NO 0
#define ERROR_SOCKET_OPEN 1
#define ERROR_CONNECT 2
#define ERROR_IO 3

#define BUFFER_SIZE 1024
#define PORT 23423

// Sends what is typed (or piped) to the server and prints what the server sends, in a single loop: at the end of the
// input it tells the server nothing else is coming and waits for it to close, and it ends when the server closes
int main(int argc, char *argv[]) {
	struct sockaddr_in serverData;
	char buffer[BUFFER_SIZE];
	int returnValue = ERROR_NO, fd;

	if ((fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
		perror("Opening socket");
		return ERROR_SOCKET_OPEN;
	}

	memset(&serverData, 0, sizeof(serverData));
	serverData.sin_family = AF_INET;
	serverData.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	serverData.sin_port = htons(PORT);

	if (connect(fd, (struct sockaddr *)&serverData, sizeof(serverData)) < 0) {
		perror("Error connecting");
		close(fd);
		return ERROR_CONNECT;
	}

	struct pollfd fds[2] = {
		{ .fd = STDIN_FILENO, .events = POLLIN },
		{ .fd = fd, .events = POLLIN }
	};
	while (1) {
		if (poll(fds, 2, -1) == -1) {
			perror("poll");
			returnValue = ERROR_IO;
			break;
		}

		if (fds[1].revents & (POLLIN | POLLHUP | POLLERR)) {
			ssize_t bytesRead = recv(fd, buffer, BUFFER_SIZE - 1, 0);
			if (bytesRead <= 0) {
				break; // The server closed the connection
			}
			buffer[bytesRead] = '\0';
			printf("Received: \"%s\"\n", buffer);
		}

		if (fds[0].revents & (POLLIN | POLLHUP | POLLERR)) {
			ssize_t bytesRead = read(STDIN_FILENO, buffer, BUFFER_SIZE);
			if (bytesRead <= 0) {
				shutdown(fd, SHUT_WR); // End of input: the server sees it as the client leaving
				fds[0].fd = -1;        // poll() ignores negative fds
			} else if (send(fd, buffer, bytesRead, MSG_NOSIGNAL) == -1) {
				perror("send"); // The server left (MSG_NOSIGNAL turns SIGPIPE into this error)
				returnValue = ERROR_IO;
				break;
			}
		}
	}

	close(fd);
	return returnValue;
}
