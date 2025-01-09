# Lexems as simple regexps ( first match gives lexem type !)

blank                [ \t]+
newline              \n+
comment              \#^\n*

#Etiquettes
colon                :
semicolon            ;

/*# Place keywords before identifiers !
keyword :: if        if
keyword :: else      else



identifier           [a-zA-Z_][a-zA-Z_0-9]*
*/

# Numbers
# Match floats by longest regexp first !
number :: float      [0-9]+\.?[0-9]*[eE][-\+]?[0-9]+
number :: float      [0-9]+\.[0-9]*
number :: uint       [0-9]+


# Constantes de differents types
paren   :: left        (
paren   :: right       )
brack   :: left        [
brack   :: right       ]
integer :: dec         [\+\-]?[0-9]+
integer :: hex         0x[a-fA-F0-9]+
string                 \".*\"
symbol                 ^[0-9].*
pycst   :: None        None
pycst   :: True        True
pyscst  :: False       False

# Mnemoniques jeu instruction du bytecode
insn :: nparms         nparms

# Directives
dir :: set
dir :: interned
dir :: consts
dir :: names
dir :: text
dir :: line




