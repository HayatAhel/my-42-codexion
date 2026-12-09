/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:57:13 by hahel             #+#    #+#             */
/*   Updated: 2026/12/09 20:37:10 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <errno.h>
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <string.h>
# include <time.h>
# include <unistd.h>

typedef enum e_scheduler
{
	SCHEDULER_FIFO,
	SCHEDULER_EDF
}					t_scheduler;

typedef enum e_stop_reason
{
	STOP_RUNNING,
	STOP_COMPLETED,
	STOP_BURNOUT,
	STOP_RUNTIME_ERROR
}					t_stop_reason;

typedef struct s_config
{
	int				coder_count;
	int				compiles_required;
	int64_t			burnout_us;
	int64_t			compile_us;
	int64_t			debug_us;
	int64_t			refactor_us;
	int64_t			cooldown_us;
	t_scheduler		scheduler;
}					t_config;

typedef struct s_request
{
	int				coder_id;
	uint64_t		arrival_seq;
	int64_t			deadline_us;
}					t_request;

typedef struct s_heap
{
	t_request		*requests[2];
	int				size;
}					t_heap;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	int				owner_id;
	int64_t			ready_at_us;
	t_heap			heap;
}					t_dongle;

typedef struct s_coder
{
	pthread_t		thread;
	int				id;
	struct s_sim	*sim;
	int				left_idx;
	int				right_idx;
	int64_t			last_compile_start_us;
	int				completed_compiles;
	bool			target_counted;
	bool			queued;
	bool			has_dongles;
	t_request		request;
}					t_coder;

typedef struct s_sim
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	print_mutex;
	pthread_cond_t	start_cond;
	int64_t			start_us;
	bool			started;
	t_stop_reason	stop_reason;
	uint64_t		ready_thread_count;
	int				reached_target_count;
	uint64_t		next_arrival_seq;
	bool			state_mutex_initialized;
	bool			print_mutex_initialized;
	bool			start_cond_initialized;
	int				initialized_dongle_mutex_count;
	pthread_t		monitor_thread;
	bool			monitor_needs_join;
	int				created_coder_thread_count;
	int				joined_coder_thread_count;
}					t_sim;
typedef struct s_log_buffer
{
	char			*data;
	size_t			pos;
	size_t			capacity;
}					t_log_buffer;

bool				parse_number(const char *str, int *out);
bool				parse_config(int argc, char **argv, t_config *out);
bool				time_now(int64_t *out_us);
bool				time_add(int64_t timestamp_us, int64_t duration_us,
						int64_t *out_us);
void				pause_until(int64_t now_us, int64_t finish_us);
int64_t				elapsed_ms(int64_t now_us, int64_t start_us);
bool				request_before(const t_request *a, const t_request *b,
						t_scheduler scheduler);
void				heap_swap(t_heap *heap, int first, int second);
int					heap_best_child(const t_heap *heap, int parent,
						t_scheduler scheduler);
bool				heap_push(t_heap *heap, t_request *request,
						t_scheduler scheduler);
const t_request		*heap_peek(const t_heap *heap);
t_request			*heap_pop(t_heap *heap, t_scheduler scheduler);
bool				format_log(t_log_buffer *buffer, int64_t timestamp_ms,
						int coder_id, const char *message);
bool				log_state(t_coder *coder, int64_t now_us,
						const char *message);
bool				log_burnout(t_coder *coder, int64_t now_us);

#endif
