#include "ft_traceroute.h"

int	main(int argc, char **argv)
{
	t_trace	trace;
	struct sockaddr_in	from;	// who answered
	struct timeval		start;	// when the probe left
	struct timeval		end;	// when the answer came
	double				ms;

	memset(&trace, 0, sizeof(trace));
	trace.max_hops = DEFAULT_MAX_HOPS;
	trace.packetlen = DEFAULT_PACKETLEN;
	parse_args(argc, argv, &trace);
	create_socket(&trace);
	printf("traceroute to %s (%s), %d hops max, %d byte packets\n",
		trace.host, trace.ip, trace.max_hops, trace.packetlen);
	gettimeofday(&start, NULL);
	send_probe(&trace, 1, FIRST_PORT);
	if (recv_reply(&trace, FIRST_PORT, &from) == -1)
		printf(" *\n");
	else
	{
		gettimeofday(&end, NULL);
		ms = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
		printf(" 1  %s  %.3f ms\n", inet_ntoa(from.sin_addr), ms);
	}
	close(trace.send_fd);
	close(trace.recv_fd);
	return (0);
}
