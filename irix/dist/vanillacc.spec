product vanillacc
    id "Vanilla Conquer: Command & Conquer and Red Alert engines"
    image sw
        id "Vanilla Conquer Software"
        version VERSION
        order 9999
        subsys td default
            id "Tiberian Dawn (vanillatd)"
            replaces vanillacc.sw.td 0 VERSION
            exp vanillacc.sw.td
        endsubsys
        subsys ra default
            id "Red Alert (vanillara)"
            replaces vanillacc.sw.ra 0 VERSION
            exp vanillacc.sw.ra
        endsubsys
    endimage
endproduct
