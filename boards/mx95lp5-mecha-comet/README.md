# Building imx-oei for Mecha Comet (i.MX95)

- Board Name: `mx95lp5-mecha-comet`
- Board Revision: `B0`
- Processor (i.MX95) Revision: `B0`

## Build

```sh
$ make board=mx95lp5-mecha-comet oei=ddr DEBUG=1
```

## Build Arguments

| Option | Default | Meaning |
|---|---|---|
| `MEM_CFG_FALLBACK=<size>` | `4gb` | set fallback to size |
| `MEM_CFG_ONLY=<size>` | *(unset)* | build for one density only |

`<size>` is one of `2gb`, `4gb`, `8gb`, `16gb`.

## Adding a new DDR variant

### Step 1: Files to update -
1. Add the training file generated in the `./ddr/training`
2. Add or update the `var_<size>.c` in `./ddr/`, use the `var_8gb` as a reference.

### Step 2: Verify `ddr_ddrphy_trained_csr` shared

Due to size limitation, check that a DDR-tool timing file can share the owner's trained_csr. Densities share one copy of ddr_ddrphy_trained_csr, which is only a list of register addresses. Run this before pointing a new var_<size>.c at `ddr_shared_trained_csr`; if it fails, give that density its own copy.

```bash
$ ./tools/check_ddr_shared.py <owner timing file> <new timing file>
```