#ifndef MOD_NETWORK_H
#define MOD_NETWORK_H

char* weather_network_fetch(const char *api_key, const char *city);
void weather_network_cleanup(void);

#endif