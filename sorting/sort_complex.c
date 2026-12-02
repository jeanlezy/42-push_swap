/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeanbarr <jeanbarr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:57:31 by fercarva          #+#    #+#             */
/*   Updated: 2026/12/02 09:46:46 by jeanbarr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void		sort_complex(t_stack *a, t_stack *b);
static void	sort_part(t_stack *a, t_stack *b, t_part *part);

void	sort_complex(t_stack *a, t_stack *b)
{
	t_part	part;

	if (!a || !b || !a->head)
		return ;
	assign_index(a);
	part.loc = TOP_A;
	part.size = a->size;
	sort_part(a, b, &part);
}

static void	sort_two_part(t_stack *a, t_stack *b, t_part *part)
{
	if (part->loc != TOP_A)
	{
		move_part(a, b, part->loc, TOP_A);
		move_part(a, b, part->loc, TOP_A);
	}
	if (a->head->index > a->head->next->index)
		sa(a);
}

static void	sort_small_part(t_stack *a, t_stack *b, t_part *part)
{
	if (part->size == 1)
	{
		if (part->loc != TOP_A)
			move_part(a, b, part->loc, TOP_A);
	}
	else if (part->size == 2)
		sort_two_part(a, b, part);
	else if (part->loc == TOP_B)
		sort_three_group_b(a, b);
	else
	{
		while (part->loc != TOP_A && part->size-- > 0)
			move_part(a, b, part->loc, TOP_A);
		sort_three_group(a);
	}
}

static void	sort_part(t_stack *a, t_stack *b, t_part *part)
{
	t_split	split;

	if (part->size <= 0)
		return ;
	fix_part_loc(a, b, part);
	if (part->loc == TOP_A && is_group_sorted(a, part->size))
		return ;
	if (part->size <= 3)
	{
		sort_small_part(a, b, part);
		return ;
	}
	split_part(a, b, part, &split);
	sort_part(a, b, &split.max);
	sort_part(a, b, &split.mid);
	sort_part(a, b, &split.min);
}
