/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeanbarr <jeanbarr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:09:50 by fercarva          #+#    #+#             */
/*   Updated: 2026/12/02 09:46:19 by jeanbarr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	set_split_loc(t_loc loc, t_split *split)
{
	split->min.size = 0;
	split->mid.size = 0;
	split->max.size = 0;
	split->min.loc = BOTTOM_B;
	split->mid.loc = TOP_B;
	split->max.loc = BOTTOM_A;
	if (loc == BOTTOM_A)
		split->max.loc = TOP_A;
	else if (loc == TOP_B)
	{
		split->mid.loc = BOTTOM_A;
		split->max.loc = TOP_A;
	}
	else if (loc == BOTTOM_B)
	{
		split->min.loc = TOP_B;
		split->mid.loc = BOTTOM_A;
		split->max.loc = TOP_A;
	}
}

static int	pivot_percent(t_loc loc, int is_big)
{
	if (loc == TOP_A && is_big)
		return (58);
	if (loc == TOP_A)
		return (18);
	if (loc == BOTTOM_A && is_big)
		return (66);
	if (loc == BOTTOM_A)
		return (22);
	if (loc == TOP_B && is_big)
		return (62);
	if (loc == TOP_B)
		return (42);
	if (is_big)
		return (62);
	return (46);
}

static void	send_to(t_stack *a, t_stack *b, t_loc from, t_part *dest)
{
	move_part(a, b, from, dest->loc);
	dest->size++;
}

void	split_part(t_stack *a, t_stack *b, t_part *part, t_split *split)
{
	int	pivot_small;
	int	pivot_big;
	int	index;
	int	i;

	set_split_loc(part->loc, split);
	pivot_small = part_min(a, b, part)
		+ (part->size * pivot_percent(part->loc, 0)) / 100;
	pivot_big = part_min(a, b, part)
		+ (part->size * pivot_percent(part->loc, 1)) / 100;
	i = 0;
	while (i < part->size)
	{
		index = part_head(a, b, part->loc)->index;
		if (index >= pivot_big)
			send_to(a, b, part->loc, &split->max);
		else if (index >= pivot_small)
			send_to(a, b, part->loc, &split->mid);
		else
			send_to(a, b, part->loc, &split->min);
		i++;
	}
}
