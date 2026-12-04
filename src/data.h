#ifndef DATA_H
#define DATA_H

#include <stdint.h>

#include "map.h"
#include "set.h"

typedef struct mac_addr_t{
	unsigned char mac[6];
	unsigned char mac_zero[2];
} mac_addr_t;

typedef struct net_device_t{
	struct net_device_t *next;
	int dev_num;
	char *dev;
} net_device_t;

typedef struct resource_t{
	struct resource_t *next;
	int vmid;
	char *pool;
	char *node;
} resource_t;

typedef struct member_vm_t{
	struct member_vm_t *next;
	int vmid;
	char *name;
	char *node;
} member_vm_t;

typedef struct vm_config_t{
	struct vm_config_t *next;
	int vmid;
	setref_t *name;
	setref_t *node;
	net_device_t *devs;
} vm_config_t;

typedef struct pool_t{
	vm_config_t *members;
	int router_vmid;
	mac_addr_t router_mac;
	char *pool_name;
	int seen;
} pool_t;

typedef struct pools_list_t{
	pthread_mutex_t lock;
	size_t num_configs;
	map_t *vmid_map;
	map_t *mac_map;
	set_t *node_names;
	set_t *vm_names;
} pools_list_t;

pools_list_t *init_pools_list();
int add_pool(pools_list_t *list, pool_t *pool);
pool_t *get_pool_by_vmid(pools_list_t *list, int vmid);
pool_t *get_pool_by_mac(pools_list_t *list, mac_addr_t mac);
void delete_pool(pools_list_t *list, int vmid);
void free_pools_list(pools_list_t *list);
void free_members(pools_list_t *list, vm_config_t *current);

#endif
