#ifndef PORT_CLASSIFY_H
#define PORT_CLASSIFY_H

typedef enum { PORT_OPEN, PORT_CLOSED, PORT_FILTERED } port_state_t;

port_state_t classify_port(int got_reply, int syn_ack, int rst);

#endif
