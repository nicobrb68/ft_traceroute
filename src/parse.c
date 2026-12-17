#include "ft_traceroute.h"

/*
** Every option we handle, see t_option in ft_traceroute.h.
** A bonus option = one more line here + what it does in apply_option.
** The last line (all empty) marks the end of the list.
*/
static const t_option	g_options[] = {
	{0, "help", NULL},
	{0, NULL, NULL}
};

/* Do what the option asks */
static void	apply_option(const t_option *opt, char *prog)
{
	if (opt->name != NULL && strcmp(opt->name, "help") == 0)
		print_help(prog);
}

/* Long option: "--help". The name must be exact, a value comes after '=' */
static void	parse_long(char **argv, int i)
{
	char	*arg;
	char	*value;	// what follows '=', or NULL
	size_t	len;	// length of the name, without "--" and "=..."

	arg = argv[i];
	value = strchr(arg, '=');
	if (value != NULL)
		len = value - (arg + 2);
	else
		len = strlen(arg + 2);
	for (int k = 0; g_options[k].letter != 0 || g_options[k].name != NULL; k++)
	{
		if (g_options[k].name != NULL && strlen(g_options[k].name) == len
			&& strncmp(arg + 2, g_options[k].name, len) == 0
			&& value == NULL)
		{
			apply_option(&g_options[k], argv[0]);
			return ;
		}
	}
	/* unknown name, or a value given to an option that takes none */
	if (value != NULL)
		fprintf(stderr, "Bad option `%s' (with arg `%s') (argc %d)\n", arg, value + 1, i);
	else
		fprintf(stderr, "Bad option `%s' (argc %d)\n", arg, i);
	exit(EXIT_USAGE);
}

/* Short options: "-n", or grouped "-nr" -> one letter at a time */
static void	parse_short(char **argv, int i)
{
	char	*arg;
	int		k;

	arg = argv[i];
	for (int j = 1; arg[j] != '\0'; j++)
	{
		k = 0;
		while ((g_options[k].letter != 0 || g_options[k].name != NULL)
			&& g_options[k].letter != arg[j])
			k++;
		if (g_options[k].letter == 0)	// reached the end of the list
		{
			fprintf(stderr, "Bad option `-%c' (argc %d)\n", arg[j], i);
			exit(EXIT_USAGE);
		}
		apply_option(&g_options[k], argv[0]);
	}
}

/*
** packetlen, the 2nd argument: read like strtoul with base 0, so "0x40"
** and "0100" are 64, like the reference. A number too big for an int
** becomes negative: then it is ignored, like the reference does.
*/
static void	parse_packetlen(char **argv, int i, t_trace *trace)
{
	char	*end;
	int		n;

	n = (int)strtoul(argv[i], &end, 0);
	if (argv[i][0] == '\0' || *end != '\0')
	{
		fprintf(stderr, "Cannot handle \"packetlen\" cmdline arg `%s' on position 2 (argc %d)\n",
			argv[i], i);
		exit(EXIT_USAGE);
	}
	if (n >= 0)
		trace->packetlen = n;
}

/*
** Read the command line in the order of the reference:
** 1. every option, wherever it is; the other words are kept aside
** 2. too many words, then no host
** 3. the host (resolved now), then packetlen
** 4. the limits of the values
*/
void	parse_args(int argc, char **argv, t_trace *trace)
{
	int	options_done;	// 1 after "--": everything else is a word
	int	words;			// how many non-option words
	int	host_i;			// index in argv of the host, 0 if none
	int	len_i;			// index in argv of packetlen, 0 if none
	int	extra_i;		// index in argv of the first word too many, 0 if none
	int	ret;

	if (argc == 1)
		print_help(argv[0]);
	options_done = 0;
	words = 0;
	host_i = 0;
	len_i = 0;
	extra_i = 0;
	for (int i = 1; i < argc; i++)
	{
		if (!options_done && strcmp(argv[i], "--") == 0)
			options_done = 1;
		else if (!options_done && argv[i][0] == '-' && argv[i][1] == '-')
			parse_long(argv, i);
		else if (!options_done && argv[i][0] == '-' && argv[i][1] != '\0')
			parse_short(argv, i);
		else	// a word (a lone "-" too)
		{
			words++;
			if (words == 1)
				host_i = i;
			else if (words == 2)
				len_i = i;
			else if (words == 3)
				extra_i = i;
		}
	}

	if (extra_i != 0)
	{
		fprintf(stderr, "Extra arg `%s' (position 3, argc %d)\n", argv[extra_i], extra_i);
		exit(EXIT_USAGE);
	}
	if (host_i == 0)
	{
		fprintf(stderr, "Specify \"host\" missing argument.\n");
		exit(EXIT_USAGE);
	}

	trace->host = argv[host_i];
	ret = resolve_host(trace);
	if (ret != 0)
	{
		fprintf(stderr, "%s: %s\n", trace->host, gai_strerror(ret));
		fprintf(stderr, "Cannot handle \"host\" cmdline arg `%s' on position 1 (argc %d)\n",
			trace->host, host_i);
		exit(EXIT_USAGE);
	}
	if (len_i != 0)
		parse_packetlen(argv, len_i, trace);

	if (trace->packetlen > MAX_PACKETLEN)
	{
		fprintf(stderr, "too big packetlen %d specified\n", trace->packetlen);
		exit(EXIT_USAGE);
	}
	if (trace->packetlen < MIN_PACKETLEN)
		trace->packetlen = MIN_PACKETLEN;	// smaller is raised, like the reference
}
