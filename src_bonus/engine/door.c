#include "bonus_cub3d.h"

void	calculate_open_percent(t_game *g);

void	toggle_door(t_game *g)
{
	if (g->doors.status == CLOSED)
	{
		g->doors.status = OPENING;
		g->doors.current_frame = 0;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == OPEN)
	{
		g->doors.status = CLOSING;
		g->doors.current_frame = g->doors.doors_count - 1;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == OPENING)
	{
		g->doors.status = CLOSING;
		g->doors.current_frame = g->doors.doors_count - 1 - g->doors.current_frame;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == CLOSING)
	{
		g->doors.status = OPENING;
		g->doors.current_frame = g->doors.doors_count - 1 - g->doors.current_frame;
		g->doors.last_update_time = mlx_get_time();
	}
}

void	update_door_animation(t_game *g)
{
	double	now = mlx_get_time();

	if (g->doors.status == OPENING)
	{
		if (now - g->doors.last_update_time >= 0.1)
		{
			g->doors.current_frame++;
			calculate_open_percent(g);
			g->doors.last_update_time = now;
			if (g->doors.current_frame >= g->doors.doors_count)
			{
				g->doors.current_frame = g->doors.doors_count - 1;
				g->doors.status = OPEN;
			}
		}
	}
	else if (g->doors.status == CLOSING)
	{
		if (now - g->doors.last_update_time >= 0.1)
		{
			if (g->doors.current_frame > 0)
			{
				g->doors.current_frame--;
				calculate_open_percent(g);
			}
			g->doors.last_update_time = now;
			if (g->doors.current_frame == 0)
				g->doors.status = CLOSED;
		}
	}
	g->text_info.move = 1;
}

void	calculate_open_percent(t_game *g)
{
	g->doors.open_percent = 100 - ((g->doors.current_frame / g->doors.doors_count) * 100); 
}
