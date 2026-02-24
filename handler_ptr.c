/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler_ptr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 23:36:36 by ecarabal          #+#    #+#             */
/*   Updated: 2025/12/06 20:00:09 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief the same as @fn ft_numlen but modified to 
 * accept the type that suits the treatment of pointers
 */
static int	ft_numlen_ptr(unsigned long n, int base)
{
	int	i;

	i = 0;
	if (n <= 0)
		i++;
	while (n != 0)
	{
		n = n / base;
		i++;
	}
	return (i);
}

/**
 * @brief handler of %p specifier
 */
int	handler_ptr(t_poly *allargs)
{
	int			len_num;
	uintptr_t	val;
	void		*ptr;

	len_num = 0;
	ptr = va_arg(allargs->argscpy, void *);
	if (ptr == 0)
	{
		ft_putstr_fd("(nil)", 1);
		return (5);
	}
	ft_putstr_fd("0x", 1);
	len_num += 2;
	len_num += ft_numlen_ptr((unsigned long)ptr, 16);
	val = (unsigned long)ptr;
	u_putnbr_fd_base_uns(val, 1, base_init(HEX_BASE_LO));
	return (len_num);
}
