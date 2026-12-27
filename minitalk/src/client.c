/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skteifan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 14:58:11 by skteifan          #+#    #+#             */
/*   Updated: 2025/04/20 12:35:51 by skteifan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_status = BUSY;

void	ack_handler(int signum)
{
	if (signum == SIGUSR1)
		g_status = READY;
	else if (signum == SIGUSR2)
		write(1, "Msg printed succesfully!\n", 25);
}

int	end_msg(pid_t pid)
{
	int	i;
	int	res;

	i = 8;
	while (i > 0)
	{
		res = kill(pid, SIGUSR1);
		if (res != 0)
			return (-1);
		while (g_status == BUSY)
			usleep(42);
		g_status = BUSY;
		i--;
	}
	return (0);
}

int	send_msg(pid_t pid, char *msg)
{
	int	i;
	int	k;
	int	res;

	i = 0;
	while (msg[i] != '\0')
	{
		k = 8;
		while (k--)
		{
			if ((msg[i] >> k) & 1)
				res = kill(pid, SIGUSR2);
			else
				res = kill(pid, SIGUSR1);
			if (res != 0)
				return (-1);
			while (g_status == BUSY)
				usleep(42);
			g_status = BUSY;
		}
		i++;
	}
	if (end_msg(pid) != 0)
		return (-1);
	return (0);
}

int	main(int argc, char **argv)
{
	pid_t				server_pid;
	char				*msg;
	struct sigaction	sa;

	if (argc == 3)
	{
		sa.sa_flags = 0;
		sigemptyset(&sa.sa_mask);
		sa.sa_handler = ack_handler;
		sigaction(SIGUSR1, &sa, NULL);
		sigaction(SIGUSR2, &sa, NULL);
		server_pid = ft_atoi(argv[1]);
		msg = argv[2];
		if (!msg)
			return (1);
		if (send_msg(server_pid, msg) != 0)
			write(1, "Failed to send the msg!\n", 24);
	}
	else
		write(1, "Not the expected number of arguments!\n", 38);
}
