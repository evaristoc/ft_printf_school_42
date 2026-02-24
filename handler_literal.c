/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_literal.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 16:19:58 by ecarabal          #+#    #+#             */
/*   Updated: 2025/12/04 20:11:51 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of any literal (char) value
 */
int	handler_literal(t_poly *allargs)
{
	ft_putchar_fd(allargs->literal, 1);
	return (1);
}
