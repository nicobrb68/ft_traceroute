#include "ft_traceroute.h"

/* Open the UDP socket (to send probes) and the raw ICMP socket (to receive the answers) */
void	create_socket(t_trace *trace)
{
	struct timeval	timeout;	// longest wait for an answer

	trace->send_fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (trace->send_fd == -1)
	{
		perror("socket");
		exit(2);
	}
	trace->recv_fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);	// needs root
	if (trace->recv_fd == -1)
	{
		perror("socket");
		close(trace->send_fd);
		exit(2);
	}

	timeout.tv_sec = 5;
	timeout.tv_usec = 0;
	if (setsockopt(trace->recv_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1)
	{
		perror("setsockopt");
		close(trace->send_fd);
		close(trace->recv_fd);
		exit(2);
	}
}
