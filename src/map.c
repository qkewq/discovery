#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "map.h"

map_t *map_init(size_t num_buckets){
	map_t *map = calloc(1, sizeof(map_t));
	if(!map){
		return NULL;
	}

	map->map = calloc(num_buckets, sizeof(map_node_t *));
	if(!map->map){
		free(map);
		return NULL;
	}

	map->num_buckets = num_buckets;
	map->num_keys = 0;
	return map;
}

int map_insert(map_t *map, uint64_t key, void *value, size_t value_size){
	map_node_t *node = calloc(1, sizeof(map_node_t));
	if(!node){
		return -1;
	}

	void *value_copy = calloc(value_size, sizeof(char));
	if(!value_copy){
		free(node);
		return -1;
	}

	memcpy(value_copy, value, value_size);

	node->key = key;
	node->value = value_copy;
	node->value_size = value_size;

	size_t index = key % map->num_buckets;

	node->next = map->map[index];
	map->map[index] = node;
	map->num_keys++;

	return 0;
}

void *map_lookup(map_t *map, uint64_t key, size_t *value_size){
	size_t index = key % map->num_buckets;

	map_node_t *current = map->map[index];
	while(current){
		if(current->key == key){
			*value_size = current->value_size;
			return current->value;
		}

		current = current->next;
	}

	return NULL;
}

void map_delete(map_t *map, uint64_t key){
	size_t index = key % map->num_buckets;

	map_node_t *prev = NULL;
	map_node_t *current = map->map[index];

	if(!current){
		return;
	}

	while(current){
		if(current->key == key){
			if(!prev){
				map->map[index] = current->next;
			}
			else{
				prev->next = current->next;
			}
			free(current->value);
			free(current);
			map->num_keys--;
			return;
		}

		prev = current;
		current = current->next;
	}

	return;
}

void free_map(map_t *map){
	if(!map){
		return;
	}

	map_node_t *current = NULL;
	map_node_t *next = NULL;

	for(int i = 0; i < map->num_buckets; i++){
		current = map->map[i];

		while(current){
			next = current->next;

			free(current->value);
			free(current);

			current = current->next;
		}
	}

	free(map->map);
	free(map);
}

void free_map_custom(map_t *map, custom_free_func_t custom){
	if(!map){
		return;
	}

	map_node_t *current = NULL;
	map_node_t *next = NULL;

	for(int i = 0; i < map->num_buckets; i++){
		current = map->map[i];

		while(current){
			next = current->next;

			custom(current->value);
			free(current->value);
			free(current);

			current = current->next;
		}
	}

	free(map->map);
	free(map);
}

h_map_t *h_map_init(size_t num_buckets){
	h_map_t *map = calloc(1, sizeof(h_map_t));
	if(!map){
		return NULL;
	}

	map->map = calloc(num_buckets, sizeof(h_map_node_t *));
	if(!map->map){
		free(map);
		return NULL;
	}

	map->num_keys = 0;
	map->num_buckets = num_buckets;

	return map;
}

uint64_t hash_key(char *key, int *key_size){
	uint64_t hash = 7919;

	int size = 1;
	while(*key){
		hash += *key << 2;
		hash += *key * (size << 2);
		size++;
		key++;
	}

	*key_size = size;
	return hash;
}

int h_map_insert(h_map_t *map, char *key, void *value, size_t value_size){
	h_map_node_t *node = calloc(1, sizeof(h_map_node_t));
	if(!node){
		return -1;
	}

	int key_size = 0;
	node->hash = hash_key(key, &key_size);

	node->key = calloc(key_size, sizeof(char));
	if(!node->key){
		free(node);
		return -1;
	}
	memcpy(node->key, key, key_size);

	node->value = calloc(value_size, sizeof(char));
	if(!node->value){
		free(node->key);
		free(node);
		return -1;
	}
	memcpy(node->value, value, value_size);
	node->value_size = value_size;

	node->next = map->map[node->hash % map->num_buckets];
	map->map[node->hash % map->num_buckets] = node;

	map->num_keys++;

	return 0;
}

void *h_map_lookup(h_map_t *map, char *key, size_t *value_size){
	int key_size = 0;
	uint64_t hash = hash_key(key, &key_size);

	h_map_node_t *current = map->map[hash % map->num_buckets];
	while(current){
		if(current->hash == hash){
			*value_size = current->value_size;
			return current->value;
		}
		current = current->next;
	}

	return NULL;
}

void h_map_delete(h_map_t *map, char *key){
	int key_size = 0;
	uint64_t hash = hash_key(key, &key_size);

	h_map_node_t *prev = NULL;
	h_map_node_t *current = map->map[hash % map->num_buckets];

	if(!current){
		return;
	}

	while(current){
		if(current->hash == hash){
			if(!prev){
				map->map[hash % map->num_buckets] = current->next;
			}
			else{
				prev->next = current->next;
			}
			free(current->key);
			free(current->value);
			free(current);
			map->num_keys--;
			return;
		}
		prev = current;
		current = current->next;
	}

	return;
}

void h_free_map(h_map_t *map){
	if(!map){
		return;
	}

	h_map_node_t *current = NULL;
	h_map_node_t *next = NULL;

	for(int i = 0; i < map->num_buckets; i++){
		current = map->map[i];

		while(current){
			next = current->next;

			free(current->key);
			free(current->value);
			free(current);

			current = next;
		}
	}

	free(map->map);
	free(map);
}

void h_free_map_custom(h_map_t *map, custom_free_func_t custom){
	if(!map){
		return;
	}

	h_map_node_t *current = NULL;
	h_map_node_t *next = NULL;

	for(int i = 0; i < map->num_buckets; i++){
		current = map->map[i];

		while(current){
			next = current->next;

			custom(current->value);
			free(current->key);
			free(current->value);
			free(current);

			current = next;
		}
	}

	free(map->map);
	free(map);
}
