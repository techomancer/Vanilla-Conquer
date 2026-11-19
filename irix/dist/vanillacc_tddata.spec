product vanillacc_tddata
    id "Command & Conquer Gold game data (freeware release) for vanillatd"
    image data
        id "Command & Conquer Data"
        version VERSION
        order 9999
        subsys base default
            id "Command & Conquer Gold Data"
            replaces vanillacc_tddata.data.base 0 VERSION
            exp vanillacc_tddata.data.base
        endsubsys
        subsys covert default
            id "The Covert Operations Missions"
            replaces vanillacc_tddata.data.covert 0 VERSION
            exp vanillacc_tddata.data.covert
        endsubsys
    endimage
endproduct
