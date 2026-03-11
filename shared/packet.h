#ifndef PACKET_H
#define PACKET_H

struct GamePacket
{
    int player_id;
    int sequence_number;
    float x;
    float y;
    long timestamp;
};

#endif