typedef struct NGifnet { char pad[80]; int (*if_close)(struct NGifnet *); } NGifnet;
int ngIfClose(NGifnet *ifp) { int r; r = ifp->if_close(ifp); return r; }
