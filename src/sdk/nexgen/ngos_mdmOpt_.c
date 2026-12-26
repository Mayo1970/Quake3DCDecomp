typedef struct MdmOpt {
    void *(*dspOpen)(void);
    int dspSize;
    void (*dspClose)(void);
    void *(*countryOpen)(void);
    int countrySize;
    void (*countryClose)(void);
} MdmOpt;

extern MdmOpt mdmgOptInterface;
extern unsigned char DspImage[];
extern unsigned char CountryImage[];

void *mdmDSPCodeOpen(void);
void mdmDSPCodeClose(void);
void *mdmCountryCodeOpen(void);
void mdmCountryCodeClose(void);

MdmOpt *mdmOptInit(void)
{
    mdmgOptInterface.dspOpen = mdmDSPCodeOpen;
    mdmgOptInterface.dspSize = 0;
    mdmgOptInterface.dspClose = mdmDSPCodeClose;
    mdmgOptInterface.countryOpen = mdmCountryCodeOpen;
    mdmgOptInterface.countrySize = 0;
    mdmgOptInterface.countryClose = mdmCountryCodeClose;
    return &mdmgOptInterface;
}

void mdmOptFinish(void)
{
}

void *mdmDSPCodeOpen(void)
{
    return DspImage;
}

void mdmDSPCodeClose(void)
{
}

void *mdmCountryCodeOpen(void)
{
    return CountryImage;
}

void mdmCountryCodeClose(void)
{
}
