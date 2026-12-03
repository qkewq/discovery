#include <stdlib.h>
#include <string.h>

#include "set.h"
#include "map.h"

typedef struct set_string_t{
	char *str;
	size_t num_ref;
} set_string_t;

set_t *set_init(size_t num_buckets){
	set_t *set = calloc(1, sizeof(set_t));
	if(!set){
		return NULL;
	}

	set->map = h_map_init(num_buckets);
	if(!set->map){
		free(set);
		return NULL;
	}

	return set;
}

setref_t *set_get_str(set_t *set, char *str){
	size_t value_size = 0;
	set_string_t *found = (set_string_t *)h_map_lookup(set, str, &value_size);
	if(found){
		found->num_ref++;
		return found->str;
	}

	set_string_t set_string = {0};

	size_t string_len = strlen(str) + 1;
	set_string.str = calloc(string_len, sizeof(1));
	if(!set_string.str){
		return NULL;
	}
	memcpy(set_string.str, str, string_len);

	if(h_map_insert(set, str, &set_string, sizeof(set_string)) != 0){
		free(set_string.str);
		return NULL;
	}

	set_string.num_ref = 1;
	return set_string.str;
}

void set_del_str(set_t *set, char *str){
	size_t value_size = 0;
	set_string_t *set_string = (set_string_t *)h_map_lookup(set, str, &value_size);
	if(!set_string){
		return;
	}

	set_string->num_ref--;
	if(!set_string->num_ref){
		free(set_string->str);
		h_map_delete(set, str);
	}

	return;
}

void free_set_custom(void *arg){
	set_string_t *set_string = (set_string_t *)arg;

	free(set_string->str);
}

void set_free_force(set_t *set){
	h_free_map_custom(set, free_set_custom);
}
