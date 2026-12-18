#include "ft_traceroute.h"

/* Why the destination is unreachable: " !H", " !N"... One letter per ICMP code, from 0 to 15 */
static void	print_unreach(int code)
{
	const char	*letters = "NHP-FSNHNXXNHXVC";

	if (code == ICMP_PORT_UNREACH)	// code 3: we arrived, nothing to add
		return ;
	if (code < 16)
		printf(" !%c", letters[code]);
	else
		printf(" !%d", code);
}

/*
** Send one probe, wait for its answer and print it: " IP" if it is not the
** same as the last one printed on this line, then the time, or " *".
** Returns what recv_reply returned: the ICMP type, or -1 if no answer.
*/
static int	do_probe(t_trace *trace, int ttl, int port, struct in_addr *last)
{
	struct sockaddr_in	from;	// who answered
	struct timeval		start;	// when the probe left
	struct timeval		end;	// when the answer came
	double				ms;
	int					type;
	int					code;

	gettimeofday(&start, NULL);
	send_probe(trace, ttl, port);
	if ((port - FIRST_PORT) % PROBES_PER_HOP == 0)	// first probe of the hop
		printf("%2d ", ttl);
	type = recv_reply(trace, port, &from, &code);
	gettimeofday(&end, NULL);
	if (type == -1)
		printf(" *");
	else
	{
		ms = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
		if (from.sin_addr.s_addr != last->s_addr)
			printf(" %s", inet_ntoa(from.sin_addr));
		*last = from.sin_addr;
		printf("  %.3f ms", ms);
		if (type == ICMP_DEST_UNREACH)	// only these messages have such a code
			print_unreach(code);
	}
	fflush(stdout);	// show it now, not at the end of the line
	return (type);
}

/* One line per hop: 3 probes with the same TTL, until the host answers */
void	trace_route(t_trace *trace)
{
	struct in_addr	last;		// last address printed on this line
	int				port;		// changes at each probe: it is its number
	int				arrived;	// 1 once the destination has answered

	port = FIRST_PORT;
	arrived = 0;
	for (int ttl = 1; ttl <= trace->max_hops && !arrived; ttl++)
	{
		last.s_addr = 0;	// nothing printed yet on this line
		for (int i = 0; i < PROBES_PER_HOP; i++)
		{
			if (do_probe(trace, ttl, port, &last) == ICMP_DEST_UNREACH)
				arrived = 1;
			port++;
		}
		printf("\n");
	}
}
