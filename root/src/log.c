/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:06:51 by hahel             #+#    #+#             */
/*   Updated: 2026/12/09 20:36:30 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"
#include <pthread.h>

static bool	write_line(const char *data, size_t length)
{
	size_t	offset;
	ssize_t	written;

	offset = 0;
	while (offset < length)
	{
		written = write(STDOUT_FILENO, data + offset, length - offset);
		if (written == -1 && errno == EINTR)
			continue ;
		if (written <= 0)
			return (false);
		offset = offset + (size_t)written;
	}
	return (true);
}

bool	log_state(t_coder *coder, int64_t now_us, const char *message)
{
	t_sim			*sim;
	char			line[64];
	t_log_buffer	buffer;
	int64_t			timestamp_ms;
	bool			success;

	sim = coder->sim;
	if (sim->stop_reason != STOP_RUNNING)
		return (true);
	if (pthread_mutex_lock(&sim->print_mutex) != 0)
		return (false);
	timestamp_ms = elapsed_ms(now_us, sim->start_us);
	buffer.data = line;
	buffer.pos = 0;
	buffer.capacity = sizeof(line);
	success = format_log(&buffer, timestamp_ms, coder->id, message);
	if (success)
		success = write_line(buffer.data, buffer.pos);
	if (pthread_mutex_unlock(&sim->print_mutex) != 0)
		return (false);
	return (success);
}

bool	log_burnout(t_coder *coder, int64_t now_us)
{
	t_sim			*sim;
	char			line[64];
	t_log_buffer	buffer;
	int64_t			timestamp_ms;
	bool			success;

	sim = coder->sim;
	if (sim->stop_reason != STOP_BURNOUT)
		return (true);
	if (pthread_mutex_lock(&sim->print_mutex) != 0)
		return (false);
	timestamp_ms = elapsed_ms(now_us, sim->start_us);
	buffer.data = line;
	buffer.pos = 0;
	buffer.capacity = sizeof(line);
	success = format_log(&buffer, timestamp_ms, coder->id, "burned out");
	if (success)
		success = write_line(buffer.data, buffer.pos);
	if (pthread_mutex_unlock(&sim->print_mutex) != 0)
		return (false);
	return (success);
}
