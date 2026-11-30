# Discovery

## Table of Contents

1. [Quick Install](#quick-install)
2. [About](#about)
3. [Configurations](#configuration)
3a. [ENV File](#env-file)
3b. [API Permissions](#api-permissions)
4. [Protocol](#protocol)
4a. [Version One](#version-one)

## Quick Install

```bash
git clone https://github.com/qkewq/discovery
cd discovery
cp env.example .env
# Edit .env with your proxmox api information
# See "Configuration" section for more info"
docker compose up -d --build
```

## About



## Configuration

If using docker, by default discovery uses port 8080 on the host, change the `Dockerfile` to change the port on the host and change the `Dockerfile` and `.env` if you want to use a different port inside the container.

#### ENV File

Configurations are made by creating a .env file and editing the necessary keys and values.  Syntax follows a simple `KEY=VALUE` structure with `#` and `;` making comments.  Key value pairs are as follows:

|**Key**|**Required**|**Default**|**Note**|
|--|--|--|--|
|`POLL_TIME_SECONDS`|No|`5`|How often will discovery poll the proxmox api for current VMs|
|`PROXMOX_API_KEY`|Yes|||
|`PROXMOX_TOKEN_ID`|Yes|||
|`PROXMOX_URL`|Yes|||
|`LISTEN_ADDR`|No|`127.0.0.1`|Should be 0.0.0.0 if using docker|
|`LISTEN_PORT`|No|`8080`|If using docker, changing this requires also changing the port in `compose.yml`|
|`PROXMOX_SKIP_SSL_VERIFY`|No|`false`|Should discovery skip peer and host ssl verification|

#### API Permissions

To work, discovery requires its API key to have the `VM.Audit` and `Pool.Audit` permissions applied to the resource pools it should watch.

## Protocol

#### Version One

Version one of the protocol is fairly simple with one request and one response between discovery and the client.

It is initiated by the client request message:
|VERSION|MAC ADDRESS|
|:--:|:--:|
|`0x01`|`6 bytes`|

Version is always set to `0x01` followed by six bytes making the desired mac address.

<!--
+------+-------------+
| VERS | MAC ADDRESS |
+------+-------------+
| 0x01 |   6 bytes   |
+------+-------------+
-->

Discovery then responds with a single response message:

|RESPONSE CODE|CONFIG SIZE|CONFIG|
|:--:|:--:|:--:|
|`1 byte`|`2 bytes`|`variable`|

Value for response code are currently defined as:
- `0x00` - SUCCESS
- `0x01` - SERVER ERROR
- `0x02` - NOT FOUND
- `0x03` - BAD VERSION

If a response contains any response code other than `0x00 - Success` then no other data will follow and the connection will be terminated.  If the response code indicated success then the next two bytes are the length of the configuration in bytes, in network byte order.  Once the entire config is sent the connection will be terminated.

Config is comprised of a json array containing the VMs configuration as well as the resource pool it is in.

<!--
+----------+-------------+----------+
| RES CODE | CONFIG SIZE |  CONFIG  |
+----------+-------------+----------+
|  1 byte  |   2 bytes   | VARIABLE |
+----------+-------------+----------+
-->

```mermaid
sequenceDiagram
	Client->>Discovery: Request Message
	Discovery->>Client: Response Message
```



