
#include "dynamic_list.h"
#include "activations.h"
#include "layer.h"
#include "sequential.h"
#include "bambu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
	BambuDataFrame table = Bambu.open_csv("house.csv", ',');
	table.print(&table, 10);

	return 0;
}
