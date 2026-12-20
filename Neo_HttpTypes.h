#ifndef NEO_HTTP_TYPES_H
#define NEO_HTTP_TYPES_H

#include "Neo_Types.h"

/* Statically connected application ports, independent of HTTP/native handles. */
typedef struct {
    Neo_StatusType (*page)(char *text, uint32 capacity, uint32 *length);
    Neo_StatusType (*metrics)(char *text, uint32 capacity, uint32 *length);
    Neo_StatusType (*frame)(boolean capture, Neo_FrameType *frame);
    Neo_StatusType (*stream_next)(uint64 after_sequence, uint32 timeout_ms, Neo_FrameType *frame);
    Neo_StatusType (*photo)(Neo_FrameType *frame);
    Neo_StatusType (*profile)(char *text, uint32 capacity, uint32 *length);
    Neo_StatusType (*select_profile)(const char *name);
    Neo_StatusType (*release)(Neo_BufferTokenType token);
    void (*stream_opened)(void);
    void (*stream_frame)(const Neo_FrameType *frame, boolean sent, uint32 send_us);
    /** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00005], TRACE[SRS_NeoCam_00007]
     *  @details Writes the external network status as JSON text. The text never contains
     *           the passphrase.
     *  @param[out] text     Buffer for the text.
     *  @param[in]  capacity Size of the buffer in bytes.
     *  @param[out] length   Number of bytes written.
     *  @return  NEO_OK, or an error status when the status cannot be read or does not fit.
     */
    Neo_StatusType (*network)(char *text, uint32 capacity, uint32 *length);
    /** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00003], TRACE[SRS_NeoCam_00007]
     *  @details Asks the camera to store and join an external network.
     *  @param[in] ssid     Null-terminated network name.
     *  @param[in] password Null-terminated passphrase, only valid during the call; the
     *             callee must not keep the pointer.
     *  @return  NEO_OK when the network was stored and joining started; NEO_E_PARAM for
     *           an unusable name or passphrase; otherwise the storage or driver status.
     */
    Neo_StatusType (*join_network)(const char *ssid, const char *password);
    /** @brief   TRACE[NEOCAM-SWS-NeoContracts-003], TRACE[SRS_NeoCam_00006]
     *  @details Asks the camera to forget the external network.
     *  @return  NEO_OK, also when no network was stored; otherwise the storage or driver status.
     */
    Neo_StatusType (*forget_network)(void);
} Neo_HttpPortsType;

#endif
