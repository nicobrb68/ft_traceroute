#ifndef FT_TRACEROUTE_H
# define FT_TRACEROUTE_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <netdb.h>			// getaddrinfo, freeaddrinfo, gai_strerror
# include <arpa/inet.h>		// inet_ntop
# include <netinet/in.h>	// struct sockaddr_in
# include <unistd.h>
# include <errno.h>
# include <netinet/ip.h>		// struct iphdr
# include <netinet/ip_icmp.h>	// struct icmphdr
# include <netinet/udp.h>		// struct udphdr
# include <sys/time.h>			// struct timeval

# define EXIT_USAGE 2			// exit code of every command line error
# define DEFAULT_MAX_HOPS 30
# define DEFAULT_PACKETLEN 60	// IP header (20) + UDP header (8) + 32 data bytes
# define MIN_PACKETLEN 28		// IP header + UDP header, no data
# define MAX_PACKETLEN 65000	// biggest packetlen the reference accepts
# define FIRST_PORT 33434		// first destination port, nobody listens there
# define PROBES_PER_HOP 3
# define HEADERS_SIZE 28		// IP header (20) + UDP header (8)

/*
** One option of the command line.
**	letter		short form: 'm' for -m, 0 if there is none
**	name		long form: "max-hops" for --max-hops, NULL if there is none
**	arg_name	name of its value in error messages ("max_ttl"), NULL if it takes none
*/
typedef struct s_option
{
	char	letter;
	char	*name;
	char	*arg_name;
}	t_option;

typedef struct s_trace
{
	char				*host;
	struct sockaddr_in	addr;					// the address in binary form, used to send packets
	char				ip[INET_ADDRSTRLEN];	// the same address as text, "8.8.8.8", for display
	int					max_hops;
	int					packetlen;				// full packet size: IP + UDP headers + data
	int					send_fd;
	int					recv_fd;

}	t_trace;

void	print_help(char *prog);
void	parse_args(int argc, char **argv, t_trace *trace);
int		resolve_host(t_trace *trace);
void	create_socket(t_trace *trace);
void	send_probe(t_trace *trace, int ttl, int port);
int		recv_reply(t_trace *trace, int port, struct sockaddr_in *from, int *code);
void	trace_route(t_trace *trace);

#endif
