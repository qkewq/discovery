#ifndef SET_H
#define SET_H

typedef struct h_map_t h_map_t;

typedef char setref_t;
typedef h_map_t set_t;

set_t *set_init(size_t num_buckets);
setref_t *set_get_str(set_t *set, char *str);
void set_del_str(set_t *set, char *str);
void set_free_force(set_t *set);

#endif
