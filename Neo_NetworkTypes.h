#ifndef NEO_NETWORK_TYPES_H
#define NEO_NETWORK_TYPES_H

#include "Neo_Types.h"

/** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00003]
 *  @details Longest network name and passphrase a user can enter, without the terminator.
 *           They equal the WPA2-Personal limits and the limits of the Wi-Fi stack.
 */
#define NEO_NETWORK_SSID_MAX_LENGTH 32U
#define NEO_NETWORK_PASSWORD_MAX_LENGTH 63U

/** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00005], TRACE[SRS_NeoCam_00002]
 *  @details Link to an external network. The camera's own access point is not part of
 *           this state: it stays available in every value.
 */
typedef enum {
    NEO_NETWORK_NOT_CONFIGURED = 0, /* No external network stored. */
    NEO_NETWORK_CONNECTING,         /* Joining, or waiting for the next attempt. */
    NEO_NETWORK_CONNECTED           /* Joined and holding an IPv4 address. */
} Neo_NetworkStateType;

/** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00005]
 *  @details Cause of the latest failed attempt to join, as shown to the user.
 */
typedef enum {
    NEO_NETWORK_FAILURE_NONE = 0,
    NEO_NETWORK_FAILURE_NOT_FOUND,  /* No such network in range. */
    NEO_NETWORK_FAILURE_AUTH,       /* Passphrase rejected. */
    NEO_NETWORK_FAILURE_OTHER
} Neo_NetworkFailureType;

/** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00005], TRACE[SRS_NeoCam_00007]
 *  @details Status shown to the user. It has no passphrase member, so by construction it
 *           cannot carry the passphrase.
 */
typedef struct {
    Neo_NetworkStateType state;
    Neo_NetworkFailureType failure;
    char ssid[NEO_NETWORK_SSID_MAX_LENGTH + 1U]; /* Empty when not configured. */
    uint8 address[4];                            /* IPv4 on the external network; zero unless connected. */
} Neo_NetworkStatusType;

#endif
