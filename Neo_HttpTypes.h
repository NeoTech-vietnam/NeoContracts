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
    /* Home network setup. The status text never contains the passphrase; the passphrase
     * given to join_network is only valid during the call. */
    Neo_StatusType (*network)(char *text, uint32 capacity, uint32 *length);
    Neo_StatusType (*join_network)(const char *ssid, const char *password);
    Neo_StatusType (*forget_network)(void);
} Neo_HttpPortsType;

#endif
