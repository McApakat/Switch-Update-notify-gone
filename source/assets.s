    .section .rodata
    .macro asset name, file
    .balign 8
    .global \name
\name:
    .incbin "\file"
    .global \name\()_end
\name\()_end:
    .endm
    asset font_bold,  "font_bold.ttf"
    asset font_black, "font_black.ttf"
    .balign 8
