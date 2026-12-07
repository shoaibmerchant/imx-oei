# Building imx-oei for Mecha Comet (i.MX95)

- Board Name: `mx95lp5-mecha-comet`
- Revision: `A0`

## Builds the default DDR Size (4GB)

```sh
$ make board=mx95lp5-mecha-comet oei=ddr DEBUG=1
```

## To specify the DDR in the build command
```sh
# DDR Size: 4GB
$ make board=mx95lp5-mecha-comet oei=ddr DDR_CONFIG=MIMX95_LPDDR5_4GB_15X15_1866MTS_FW2024.09_timing DEBUG=1

# DDR Size: 8GB
$ make board=mx95lp5-mecha-comet oei=ddr DDR_CONFIG=MIMX95_LPDDR5_8GB_15X15_1866MTS_FW2024.09_timing DEBUG=1
```
