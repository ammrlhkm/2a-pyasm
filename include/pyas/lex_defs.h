# Lexems as simple regexps ( first match gives lexem type !)

blank                [ \t]+
newline              \n+
comment              \#^\n*

#Etiquettes
colon                :
semicolon            ;


# Numbers
# Match floats by longest regexp first !
number::float      [0-9]+\.?[0-9]*[eE][-\+]?[0-9]+
number::float      [0-9]+\.[0-9]*
number::uint       [0-9]+


# Constantes de differents types
paren::left        (
paren::right       )
brack::left        \[
brack::right       \]
integer::dec       [\+\-]?[0-9]+
integer::hex       0x[a-fA-F0-9]+
string             \".*\"
symbol             [a-zA-Z_][0-9a-zA-Z_]*
pycst::None        [Nn][Oo][Nn][Ee]
pycst::True        [Tt][Rr][Uu][Ee]
pyscst::False      [Ff][Aa][Ll][Ss][Ee]

# Mnemoniques jeu instruction du bytecode
insn::0
insn::1

# Directives
dir::set         .set
dir::interned    .interned
dir::consts      .consts
dir::names       .names
dir::text        .text
dir::line        .line




