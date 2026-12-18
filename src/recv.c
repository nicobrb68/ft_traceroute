#include "ft_traceroute.h"

/* True if this ICMP error is about our probe: same host, same port in the copy */
static int	is_our_probe(t_trace *trace, struct icmphdr *icmp, int len, int port)
{
	struct iphdr	*inner_ip;
	struct udphdr	*inner_udp;

	if (len < 8 + 20 + 8)	// too short to hold the copy
		return (0);
	inner_ip = (struct iphdr *)((char *)icmp + 8);
	if (len < 8 + inner_ip->ihl * 4 + 8)	// the copied IP header may have options
		return (0);
	inner_udp = (struct udphdr *)((char *)inner_ip + inner_ip->ihl * 4);
	return (inner_ip->protocol == IPPROTO_UDP
		&& inner_ip->daddr == trace->addr.sin_addr.s_addr
		&& ntohs(inner_udp->dest) == port);
}

/* Wait for the answer to our probe. Returns its ICMP type, or -1 if none came */
int	recv_reply(t_trace *trace, int port, struct sockaddr_in *from, int *code)
{
	char			packet[1500];
	struct icmphdr	*icmp;
	socklen_t		from_len;
	int				hlen;	// size of the IP header
	int				res;

	while (1)
	{
		from_len = sizeof(*from);
		res = recvfrom(trace->recv_fd, packet, sizeof(packet), 0,
				(struct sockaddr *)from, &from_len);
		if (res == -1)	// nothing in time
			return (-1);
		hlen = ((struct iphdr *)packet)->ihl * 4;
		icmp = (struct icmphdr *)(packet + hlen);
		if (res < hlen + 8)	// too short
			continue ;
		if ((icmp->type == ICMP_TIME_EXCEEDED || icmp->type == ICMP_DEST_UNREACH)
			&& is_our_probe(trace, icmp, res - hlen, port))
		{
			*code = icmp->code;
			return (icmp->type);
		}
	}
}
