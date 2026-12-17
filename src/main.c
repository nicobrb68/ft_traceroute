#include "ft_traceroute.h"

int	main(int argc, char **argv)
{
	t_trace	trace;

	memset(&trace, 0, sizeof(trace));
	trace.max_hops = DEFAULT_MAX_HOPS;
	trace.packetlen = DEFAULT_PACKETLEN;
	parse_args(argc, argv, &trace);
	create_socket(&trace);
	printf("traceroute to %s (%s), %d hops max, %d byte packets\n",
		trace.host, trace.ip, trace.max_hops, trace.packetlen);
	send_probe(&trace, 1, FIRST_PORT);
	close(trace.send_fd);
	close(trace.recv_fd);
	return (0);
}
