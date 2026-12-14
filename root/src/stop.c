/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:15:07 by hahel             #+#    #+#             */
/*   Updated: 2026/12/14 20:22:44 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	find_expired(t_sim *sim, int64_t now_us)
{
	int	i;
	int	best;

	i = 0;
	best = -1;
	while (i < sim->config.coder_count)
	{
		if (sim->config.burnout_us <= now_us
			- sim->coders[i].last_compile_start_us)
			if (best == -1
				|| sim->coders[best].last_compile_start_us > sim->coders[i].last_compile_start_us
				|| (sim->coders[best].last_compile_start_us == sim->coders[i].last_compile_start_us
					&& sim->coders[i].id < sim->coders[best].id))
				best = i;
		i++;
	}
	return (best);
}
