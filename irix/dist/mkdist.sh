#!/bin/sh
# Build the inst distributions (run on IRIX as root, from anywhere):
#   sh irix/dist/mkdist.sh [sw] [tddata] [radata]     (default: all three)
# Output: irix/out/vanillacc-<date>.tardist (vanillatd + vanillara),
#         irix/out/vanillacc_tddata-<ver>.tardist, vanillacc_radata-<ver>.tardist
# Inputs: irix/vanillatd, irix/vanillara (built), data/*.MIX + data/covert/
#         for TD, data/ra/ for RA (extracted from the freeware ISOs, see irix/dist/README).
P=/files/prj/Vanilla-Conquer
D=$P/irix/dist
OUT=$P/irix/out
T=/tmp/vcdist
# Same-day rebuild: remove the installed one first (inst -a -R vanillacc), or
# set SWVER to a higher number.
SWVER=${SWVER:-`date +%Y%m%d`}
# The data never changes: bump only if the data packages' contents do.
DATAVER=20261118

# stage <product> <version>: fill $T/<product>/root first, then call this
gen() {
    prod=$1; ver=$2; shift 2
    sed "s/VERSION/$ver/g" $D/$prod.spec > $T/$prod/$prod.spec
    sort -k 5,6 $D/$prod.idb -o $T/$prod/$prod.idb
    rm -rf $T/$prod/out; mkdir -p $T/$prod/out $OUT
    /usr/sbin/gendist -sbase $T/$prod/root -idb $T/$prod/$prod.idb \
        -spec $T/$prod/$prod.spec -dist $T/$prod/out "$@" || exit 1
    (cd $T/$prod/out && tar cf $OUT/$prod-$ver.tardist *) || exit 1
    ls -l $OUT/$prod-$ver.tardist
    rm -rf $T/$prod
}

for what in ${*:-sw tddata radata}; do
    case $what in
    sw)
        R=$T/vanillacc/root
        rm -rf $T/vanillacc; mkdir -p $R/usr/games/cc $R/usr/games/ra $R/usr/lib/filetype/install/iconlib
        cp $P/irix/vanillatd $R/usr/games/cc/ && cp $P/irix/vanillara $R/usr/games/ra/ || exit 1
        strip $R/usr/games/cc/vanillatd $R/usr/games/ra/vanillara
        /usr/sbin/tag 0x56435444 $R/usr/games/cc/vanillatd
        /usr/sbin/tag 0x56435241 $R/usr/games/ra/vanillara
        for g in td ra; do
            cp $D/vanilla$g.sh $R/usr/games/vanilla$g
            cp $D/vanilla$g.ftr $R/usr/lib/filetype/install/
            cp $P/irix/icons/vanilla$g.fti $R/usr/lib/filetype/install/iconlib/
        done
        chmod 755 $R/usr/games/vanillatd $R/usr/games/vanillara
        gen vanillacc $SWVER
        ;;
    tddata)
        R=$T/vanillacc_tddata/root
        rm -rf $T/vanillacc_tddata; mkdir -p $R/usr/games/cc
        cp $P/data/*.MIX $P/data/covert/SC-00?.MIX $R/usr/games/cc/ || exit 1
        gen vanillacc_tddata $DATAVER -nocompress
        ;;
    radata)
        R=$T/vanillacc_radata/root
        rm -rf $T/vanillacc_radata; mkdir -p $R/usr/games/ra/allied $R/usr/games/ra/soviet
        cp $P/data/ra/REDALERT.MIX $R/usr/games/ra/ || exit 1
        cp $P/data/ra/allied/MAIN.MIX $R/usr/games/ra/allied/ || exit 1
        cp $P/data/ra/soviet/MAIN.MIX $R/usr/games/ra/soviet/ || exit 1
        gen vanillacc_radata $DATAVER -nocompress
        ;;
    *) echo "unknown: $what"; exit 1 ;;
    esac
done
