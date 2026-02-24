/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_int.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:36:25 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/28 23:36:25 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of %i specifier
 */
int	handler_int(t_poly *allargs)
{
	int	entry;

	entry = va_arg(allargs->argscpy, int);
	u_putnbr_fd_base(entry, 1, base_init(DEC_BASE));
	return (ft_numlen(entry, 10));
}
