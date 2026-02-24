/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_uns.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:36:57 by ecarabal          #+#    #+#             */
/*   Updated: 2025/12/04 20:20:32 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief handler of %u specifier
 */
int	handler_uns(t_poly *allargs)
{
	unsigned int	entry;

	entry = va_arg(allargs->argscpy, unsigned int);
	u_putnbr_fd_base_uns(entry, 1, base_init(DEC_BASE));
	return (ft_numlen(entry, 10));
}
