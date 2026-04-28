Name = codexion
CFLAGS = -Wall -Wextra -Werror -pthread -g
CFILES = codexion.c 1-parsing.c  2-initiation.c 3-simulation.c\
		 4-scheduler.c 5-nex_scheduler.c 6-ft_monitor.c
OFILES = $(CFILES:.c=.o)

all : $(Name)
$(Name) : $(OFILES)
	@cc $(CFLAGS) $(OFILES) -o $@
%.o: %.c ft_codexion.h
	@cc $(CFLAGS) -c $< -o $@
clean:
	@rm -f $(OFILES)
fclean:clean
	@rm -f $(Name)
re: fclean all

.PHONY: all clean fclean re