#include "ft_traceroute.h"

/* Open the UDP socket (to send probes) and the raw ICMP socket (to receive the answers) */
void	create_socket(t_trace *trace)
{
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
}
