product vanillacc_radata
    id "Red Alert game data (freeware release) for vanillara"
    image data
        id "Red Alert Data"
        version VERSION
        order 9999
        subsys base default
            id "Red Alert Base Data (REDALERT.MIX)"
            replaces vanillacc_radata.data.base 0 VERSION
            exp vanillacc_radata.data.base
        endsubsys
        subsys allied default
            id "Red Alert Allied Disc (CD1)"
            replaces vanillacc_radata.data.allied 0 VERSION
            exp vanillacc_radata.data.allied
        endsubsys
        subsys soviet default
            id "Red Alert Soviet Disc (CD2)"
            replaces vanillacc_radata.data.soviet 0 VERSION
            exp vanillacc_radata.data.soviet
        endsubsys
    endimage
endproduct
