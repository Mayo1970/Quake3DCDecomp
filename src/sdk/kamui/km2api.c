/* Kamui2 (0xbb5ec): four stubs that return 120, then a status check of the last
   texture DMA. */
int kmyGetLastTextureDMAID(void);
int kmyQueryFinishDMA(int n);

int kmDiscardVertexBuffer(void)
{
    return 120;
}

int kmStopDisplayFrameBuffer(void)
{
    return 120;
}

int kmChangeLatencyModel(void)
{
    return 120;
}

int kmQueryFinishFlushVertexBuffer(void)
{
    return 120;
}

int kmQueryFinishLastTextureDMA(void)
{
    int r;

    if (kmyQueryFinishDMA(kmyGetLastTextureDMAID()) == 0x101) {
        r = 0;
    } else {
        r = 120;
    }
    return r;
}
