#include "ft_traceroute.h"

/* Send one UDP probe to the host, with this TTL, to this port */
void	send_probe(t_trace *trace, int ttl, int port)
{
	char	data[MAX_PACKETLEN - HEADERS_SIZE];	// the content does not matter

	memset(data, 0, sizeof(data));
	/* 1. the TTL: the kernel writes it in the IP header of our next packets */
	if (setsockopt(trace->send_fd, IPPROTO_IP, IP_TTL, &ttl , sizeof(ttl)) == -1)
	{
		perror("setsockopt");
		exit(2);
	}
	/* 2. the destination port, in network byte order */
	trace->addr.sin_port = htons(port);
	/* 3. send only the data: the kernel adds the IP and UDP headers */
	if (sendto(trace->send_fd, data, trace->packetlen - HEADERS_SIZE, 0, (struct sockaddr *)&trace->addr, sizeof(trace->addr)) == -1)
	{
		perror("sendto");
		exit(1);
	}
}