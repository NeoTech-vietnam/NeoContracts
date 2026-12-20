#ifndef NEO_NETWORK_TYPES_H
#define NEO_NETWORK_TYPES_H

#include "Neo_Types.h"

#define NEO_NETWORK_SSID_MAX_LENGTH 32U
#define NEO_NETWORK_PASSWORD_MAX_LENGTH 63U

/* Link to the user's home network. The camera's own access point is not part of this
 * state: it stays available in every value. */
typedef enum {
    NEO_NETWORK_NOT_CONFIGURED = 0, /* No home network stored. */
    NEO_NETWORK_CONNECTING,         /* Joining, or waiting for the next attempt. */
    NEO_NETWORK_CONNECTED           /* Joined and holding an IPv4 address. */
} Neo_NetworkStateType;

/* Cause of the latest failed attempt. */
typedef enum {
    NEO_NETWORK_FAILURE_NONE = 0,
    NEO_NETWORK_FAILURE_NOT_FOUND,  /* No such network in range. */
    NEO_NETWORK_FAILURE_AUTH,       /* Passphrase rejected. */
    NEO_NETWORK_FAILURE_OTHER
} Neo_NetworkFailureType;

/* Status shown to the user. By construction it cannot carry the passphrase. */
typedef struct {
    Neo_NetworkStateType state;
    Neo_NetworkFailureType failure;
    char ssid[NEO_NETWORK_SSID_MAX_LENGTH + 1U]; /* Empty when not configured. */
    uint8 address[4];                            /* IPv4 on the home network; zero unless connected. */
} Neo_NetworkStatusType;

#endif
