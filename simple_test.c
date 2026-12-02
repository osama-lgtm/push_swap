#include "stacks.h"

void simple_test(t_stack **a, t_stack **b, t_bench *bench)
{
	int	pos;
	int	i;
	int	size_a;
	int	size_b;

	pos = get_min_position(*a);
	size_a = stack_size(*a);
	while (size_a != 0)
	{
		i = 0;
		while (i < pos)
		{
			pb(a, b, bench, 1);
			i++;
		}
		ra(a, bench, 1);
		size_b = stack_size(*b);
		while (size_b != 0)
		{
			pa(a, b, bench, 1);
			size_b--;
		}
		pos = get_min_position(*a);
		size_a--;
	}
}
