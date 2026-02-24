/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ecarabal <ecarabal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 18:01:51 by ecarabal          #+#    #+#             */
/*   Updated: 2025/11/23 18:01:51 by ecarabal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/**
 * @brief constructor of the look-up table; it is an ASCII table 
 * named @p handler_map of size ASCII char @p NUM_SPECIFIERS ; 
 * it is set as static so it can lives the whole session; it contains
 * the handlers, which are of same signature as @p t_handler_func
 * @warning 
 */
static const t_handler_func	*handlers_constr(void)
{
	static t_handler_func	handlers_map[NUM_SPECIFIERS];

	handlers_map['c'] = handler_char;
	handlers_map['s'] = handler_str;
	handlers_map['p'] = handler_ptr;
	handlers_map['d'] = handler_dec;
	handlers_map['i'] = handler_int;
	handlers_map['u'] = handler_uns;
	handlers_map['x'] = handler_hex;
	handlers_map['X'] = handler_hex_up;
	handlers_map['%'] = handler_literal;
	return (handlers_map);
}

/**
 * @brief processor takes @p format (str), a pointer to
 * @p len , and a pointer to the t_poly struct @p allargs .
 * The function holds the CONTEXT from where the DISPATCHER
 * is run. It prepares the literal values to be passed to
 * the handlers. It updates len with values either coming from
 * handlers or from counting literals.
 * @warning function navigates through format using pointer
 * arithmetic; a constant var handler is declared and initialized
 * according to Norm
 */
static void	context_processor(const char *format, size_t *len, t_poly *allargs)
{
	const t_handler_func	*handlers = handlers_constr();

	while (*format != '\0')
	{
		allargs->literal = *format;
		format++;
		if (!(allargs->literal == '%' && ft_strchr(SPECIFIERS, *format)))
		{
			*len += handler_literal(allargs);
			format--;
		}
		else
		{
			if (ft_isprint(*format))
				*len += handlers[(int)*format](allargs);
		}
		format++;
	}
}

/**
 * @brief core function. It initialize the values
 * of @struct @p allargs , and start the @fn 
 * context_processor.
 * @param[in] format str
 * @param[in] variadic values
 * @param[out] len
 */
int	ft_printf(const char *format, ...)
{
	size_t	len;
	t_poly	allargs;

	va_start(allargs.argscpy, format);
	allargs.literal = '\0';
	len = 0;
	context_processor(format, &len, &allargs);
	va_end(allargs.argscpy);
	return (len);
}
