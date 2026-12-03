#ifndef MAP_H
#define MAP_H

#include <stdint.h>

typedef void (*custom_free_func_t)(void *);

typedef struct map_node_t{
	struct map_node_t *next;
	uint64_t key;
	size_t value_size;
	void *value;
} map_node_t;

typedef struct map_t{
	size_t num_buckets;
	size_t num_keys;
	struct map_node_t **map;
} map_t;

map_t *map_init(size_t num_buckets);
int map_insert(map_t *map, uint64_t key, void *value, size_t value_size);
void *map_lookup(map_t *map, uint64_t key, size_t *value_size);
void map_delete(map_t *map, uint64_t key);
void free_map(map_t *map);
void free_map_custom(map_t *map, custom_free_func_t custom);

typedef struct h_map_node_t{
	struct h_map_node_t *next;
	uint64_t hash;
	char *key;
	size_t value_size;
	void *value;
} h_map_node_t;

typedef struct h_map_t{
	size_t num_buckets;
	size_t num_keys;
	struct h_map_node_t **map;
} h_map_t;

h_map_t *h_map_init(size_t num_buckets);
int h_map_insert(h_map_t *map, char *key, void *value, size_t value_size);
void *h_map_lookup(h_map_t *map, char *key, size_t *value_size);
void h_map_delete(h_map_t *map, char *key);
void h_free_map(h_map_t *map);
void h_free_map_custom(h_map_t *map, custom_free_func_t custom);

#endif
