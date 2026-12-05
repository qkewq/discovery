#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#include "data.h"

#define VMID_MAP_SIZE 100
#define MAC_MAP_SIZE 100
#define NODE_SET_SIZE 20
#define NAME_SET_SIZE 100

pools_list_t *init_pools_list(){
	pools_list_t *list = calloc(1, sizeof(pools_list_t));
	if(!list){
		return NULL;
	}

	list->num_configs = 0;
	list->vmid_map = map_init(VMID_MAP_SIZE);
	list->mac_map = map_init(MAC_MAP_SIZE);
	list->node_names = set_init(NODE_SET_SIZE);
	list->vm_names = set_init(NAME_SET_SIZE);
	pthread_mutex_init(&list->lock, NULL);

	if(!list->vmid_map || !list->mac_map || !list->node_names || !list->vm_names){
		free_map(list->vmid_map);
		free_map(list->mac_map);
		set_free_force(list->node_names);
		set_free_force(list->vm_names);
		free(list);
		return NULL;
	}

	return list;
}

int add_pool(pools_list_t *list, pool_t *pool){
	pthread_mutex_lock(&list->lock);
	if(map_insert(list->vmid_map, pool->router_vmid, pool, sizeof(pool_t)) < 0){
		pthread_mutex_unlock(&list->lock);
		return -1;
	}

	uint64_t temp_mac = 0;
	memcpy(&temp_mac, &pool->router_mac, sizeof(mac_addr_t));
	if(map_insert(list->mac_map, temp_mac, pool, sizeof(pool_t)) < 0){
		map_delete(list->vmid_map, pool->router_vmid);
		pthread_mutex_unlock(&list->lock);
		return -1;
	}
	pthread_mutex_unlock(&list->lock);

	list->num_configs++;
	return 0;
}

pool_t *get_pool_by_vmid(pools_list_t *list, int vmid){
	// theoretically only the one writer thread does this so no locking??

	size_t value_size = 0;
	pool_t *pool = (pool_t *)map_lookup(list->vmid_map, vmid, &value_size);

	return pool;
}

pool_t *get_pool_by_mac(pools_list_t *list, mac_addr_t mac){
	size_t value_size = 0;
	uint64_t temp_mac = 0;
	memcpy(&temp_mac, &mac, sizeof(mac_addr_t));
	pthread_mutex_lock(&list->lock);
	pool_t *pool = (pool_t *)map_lookup(list->mac_map, temp_mac, &value_size);
	pthread_mutex_unlock(&list->lock);

	return pool;
}

void free_net_devs(net_device_t *current){
	net_device_t *next = NULL;
	while(current){
		next = current->next;
		free(current->dev);
		current = next;
	}
}

void free_members(pools_list_t *list, vm_config_t *current){
	vm_config_t *next = NULL;

	while(current){
		next = current->next;
		set_del_str(list->vm_names, current->name);
		set_del_str(list->node_names, current->node);
		free_net_devs(current->devs);
		free(current);
		current = next;
	}
}

void delete_pool(pools_list_t *list, int vmid){
	// writer also only does this so no locking on reads??
	size_t value_size = 0;
	pool_t *pool = (pool_t *)map_lookup(list->vmid_map, vmid, &value_size);
	if(!pool){
		return;
	}

	pthread_mutex_lock(&list->lock);

	free(pool->pool_name);
	free_members(list, pool->members);
	uint64_t mac = 0;
	memcpy(&mac, &pool->router_mac, sizeof(mac_addr_t));
	map_delete(list->vmid_map, pool->router_vmid);
	map_delete(list->mac_map, mac);
	list->num_configs--;
	pthread_mutex_unlock(&list->lock);
}

void free_config_custom(void *arg){
	pool_t *pool = (pool_t *)arg;
	free(pool->pool_name);

	vm_config_t *current = pool->members;
	vm_config_t *next = NULL;
	while(current){
		next = current->next;
		// can't free set_refs name and node, but don't have since force delete
		free_net_devs(current->devs);
		free(current);
		current = next;
	}
}

void free_pools_list(pools_list_t *list){
	free_map_custom(list->mac_map, free_config_custom);
	free_map(list->vmid_map);
	set_free_force(list->node_names);
	set_free_force(list->vm_names);
	pthread_mutex_destroy(&list->lock);
}
