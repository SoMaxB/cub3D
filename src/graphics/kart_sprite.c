/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kart_sprite.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:41:41 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/11 16:22:39 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Load all kart sprite frames
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_kart_sprites(t_data *data)
{
	char	*paths[KART_FRAMES];
	int		i;
	int		w;
	int		h;

	paths[KART_FRAME_STRAIGHT] = "./textures/back.xpm";
	paths[KART_FRAME_LEFT] = "./textures/left.xpm";
	paths[KART_FRAME_RIGHT] = "./textures/right.xpm";
	
	i = 0;
	while (i < KART_FRAMES)
	{
		data->kart.frames[i] = mlx_xpm_file_to_image(data->mlx,
			paths[i], &w, &h);
		if (!data->kart.frames[i])
		{
			ft_putstr_fd("Error\nFailed to load kart sprite: ", 2);
			ft_putstr_fd(paths[i], 2);
			ft_putstr_fd("\n", 2);
			return (1);
		}
		data->kart.frame_addr[i] = mlx_get_data_addr(data->kart.frames[i],
			&data->config.tex_bpp,
			&data->config.tex_line_len,
			&data->config.tex_endian);
		i++;
	}
	data->kart.width = w;
	data->kart.height = h;
	data->kart.current_frame = KART_FRAME_STRAIGHT;
	
	// Posicionar en la parte inferior central de la pantalla
	data->kart.pos_x = (H_RES - w) / 2;
	data->kart.pos_y = V_RES - h - 50;  // 50 píxeles desde abajo
	
	printf("✅ Kart sprites loaded (%dx%d)\n", w, h);
	return (0);
}

//	Get pixel color from kart sprite
static int	get_kart_pixel(t_data *data, int frame, int x, int y)
{
	char	*pixel;
	int		color;

	pixel = data->kart.frame_addr[frame]
		+ (y * data->config.tex_line_len + x * (data->config.tex_bpp / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

//	Draw the kart sprite with chroma key transparency
void	draw_kart_sprite(t_data *data)
{
	int	x;
	int	y;
	int	screen_x;
	int	screen_y;
	int	color;

	if (!data->kart.frames[data->kart.current_frame])
		return ;
	y = 0;
	while (y < data->kart.height)
	{
		x = 0;
		while (x < data->kart.width)
		{
			color = get_kart_pixel(data, data->kart.current_frame, x, y);
			
			// Solo dibujar si NO es chroma key (verde)
			if (color != CHROMA_KEY && (color & 0x00FFFFFF) != CHROMA_KEY)
			{
				screen_x = data->kart.pos_x + x;
				screen_y = data->kart.pos_y + y;
				
				if (screen_x >= 0 && screen_x < H_RES
					&& screen_y >= 0 && screen_y < V_RES)
					draw_pixel(data, screen_x, screen_y, color);
			}
			x++;
		}
		y++;
	}
}

//	Update kart frame based on player input
void	update_kart_frame(t_data *data)
{
	static int	frame_delay = 0;
	
	// Pequeño delay para evitar cambios demasiado rápidos
	frame_delay++;
	if (frame_delay < 3)
		return ;
	frame_delay = 0;
	
	// Cambiar frame según teclas presionadas
	if (data->keys.a || data->keys.left)
		data->kart.current_frame = KART_FRAME_LEFT;
	else if (data->keys.d || data->keys.right)
		data->kart.current_frame = KART_FRAME_RIGHT;
	else
		data->kart.current_frame = KART_FRAME_STRAIGHT;
}

//	Destroy all kart sprite frames
void	destroy_kart_sprites(t_data *data)
{
	int	i;

	i = 0;
	while (i < KART_FRAMES)
	{
		if (data->mlx && data->kart.frames[i])
		{
			mlx_destroy_image(data->mlx, data->kart.frames[i]);
			data->kart.frames[i] = NULL;
		}
		i++;
	}
}
