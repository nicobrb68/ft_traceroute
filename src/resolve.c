#include "ft_traceroute.h"

/*
** Turn the host (name or IP text) into a binary IPv4 address + its text form.
** Returns 0, or the getaddrinfo error code (for gai_strerror) if it fails.
*/
int	resolve_host(t_trace *trace)
{
	struct addrinfo		hints;
	struct addrinfo		*res;
	int					ret;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET; // IPv4 only
	ret = getaddrinfo(trace->host, NULL, &hints, &res);
	if (ret != 0)
		return (ret);
	trace->addr = *(struct sockaddr_in *)res->ai_addr;	// copy it: res is freed just after
	freeaddrinfo(res);
	/* binary -> text, for display: "8.8.8.8" (cannot fail: AF_INET and a big enough buffer) */
	inet_ntop(AF_INET, &trace->addr.sin_addr, trace->ip, sizeof(trace->ip));
	return (0);
}
