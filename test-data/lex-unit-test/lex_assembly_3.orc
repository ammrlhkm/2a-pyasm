( [1:0:newline] 

 [3:0:comment] # Start pyc-objdump output [3:26:newline] 

 [5:0:dir::set] .set [5:4:blank]   [5:5:symbol] version_pyvm [5:17:blank] 	  [5:19:integer::dec] 62211 [5:24:newline] 
 [6:0:dir::set] .set [6:4:blank]   [6:5:symbol] flags [6:10:blank] 		  [6:13:integer::hex] 0x00000040 [6:23:newline] 
 [7:0:dir::set] .set [7:4:blank]   [7:5:symbol] filename [7:13:blank] 		  [7:16:string] "sample_code_assembly_3.py" [7:43:newline] 
 [8:0:dir::set] .set [8:4:blank]   [8:5:symbol] name [8:9:blank] 		  [8:12:string] "<module>" [8:22:newline] 
 [9:0:dir::set] .set [9:4:blank]   [9:5:symbol] stack_size [9:15:blank] 		  [9:18:integer::dec] 2 [9:19:newline] 
 [10:0:dir::set] .set [10:4:blank]   [10:5:symbol] arg_count [10:14:blank] 		  [10:17:integer::dec] 0 [10:18:newline] 

 [12:0:dir::interned] .interned [12:9:newline] 
 [13:0:blank] 	 [13:1:string] "a" [13:4:newline] 
 [14:0:blank] 	 [14:1:string] "t" [14:4:newline] 
 [15:0:blank] 	 [15:1:string] "<module>" [15:11:newline] 

 [17:0:dir::consts] .consts [17:7:newline] 
 [18:0:blank] 	 [18:1:number::float] 3.140000 [18:9:newline] 
 [19:0:blank] 	 [19:1:number::float] 100.000000 [19:11:newline] 
 [20:0:blank] 	 [20:1:pycst::None] None [20:5:newline] 

 [22:0:dir::names] .names [22:6:newline] 
 [23:0:blank] 	 [23:1:string] "a" [23:4:newline] 
 [24:0:blank] 	 [24:1:string] "t" [24:4:newline] 

 [26:0:dir::text] .text [26:5:newline] 
 [27:0:dir::line] .line [27:5:blank]   [27:6:integer::dec] 1 [27:7:newline] 
 [28:0:blank] 	 [28:1:insn::1::64] LOAD_CONST [28:11:blank]              [28:23:integer::dec] 0 [28:24:blank] 	 [28:25:comment] # 3.140000 [28:35:newline] 
 [29:0:blank] 	 [29:1:insn::1::5a] STORE_NAME [29:11:blank]              [29:23:integer::dec] 0 [29:24:blank] 	 [29:25:comment] # "a" [29:30:newline] 
 [30:0:dir::line] .line [30:5:blank]   [30:6:integer::dec] 2 [30:7:newline] 
 [31:0:blank] 	 [31:1:insn::1::64] LOAD_CONST [31:11:blank]              [31:23:integer::dec] 1 [31:24:blank] 	 [31:25:comment] # 100.000000 [31:37:newline] 
 [32:0:blank] 	 [32:1:insn::1::5a] STORE_NAME [32:11:blank]              [32:23:integer::dec] 1 [32:24:blank] 	 [32:25:comment] # "t" [32:30:newline] 
 [33:0:dir::line] .line [33:5:blank]   [33:6:integer::dec] 3 [33:7:newline] 
 [34:0:blank] 	 [34:1:insn::1::65] LOAD_NAME [34:10:blank]               [34:23:integer::dec] 0 [34:24:blank] 	 [34:25:comment] # "a" [34:30:newline] 
 [35:0:blank] 	 [35:1:insn::1::65] LOAD_NAME [35:10:blank]               [35:23:integer::dec] 1 [35:24:blank] 	 [35:25:comment] # "t" [35:30:newline] 
 [36:0:blank] 	 [36:1:insn::0::14] BINARY_MULTIPLY [36:16:blank]         [36:23:newline] 
 [37:0:blank] 	 [37:1:insn::1::5a] STORE_NAME [37:11:blank]              [37:23:integer::dec] 0 [37:24:blank] 	 [37:25:comment] # "a" [37:30:newline] 
 [38:0:blank] 	 [38:1:insn::1::64] LOAD_CONST [38:11:blank]              [38:23:integer::dec] 2 [38:24:blank] 	 [38:25:comment] # None [38:31:newline] 
 [39:0:blank] 	 [39:1:insn::0::53] RETURN_VALUE [39:13:blank]            [39:23:newline] 

 [41:0:comment] # Disassembled Fri Jan 10 11:53:15 2025 [41:39:newline] 

 )