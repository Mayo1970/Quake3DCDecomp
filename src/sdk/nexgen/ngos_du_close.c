typedef struct NGiocb NGiocb;
int ngIofDevClose(NGiocb *iocb);
int ngDevioClose(NGiocb *iocb)
{
    int err;
    err = ngIofDevClose(iocb);
    return err;
}
