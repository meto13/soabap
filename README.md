# soabap
This is an Open-Source Bytecode Interpreter for ABAP that I'm mainly creating for fun, for learning more about Compilers/Interpreters/Languages and to get more comfortable with C++. This is not a full interpreter and it will probably never be. My goal is to create something where someone who is curious can use this tool to mess around with ABAP without downloading MiniSAP.
## Current Progress
As of right now (27th December 2026) only the Tokenizer is somewhat up-and-running. The lexical analyzer, compiler and virtual machine will follow some time in the future. It is also the goal to provide some sort of IDE support.  
## Planned Functionality
Like mentioned above, my goal is the create something that people can mess with if they're interested. Thus the interpreter will only support the most common/important features of the language. So things like the `MESSAGE`-Keyword will probably never be supported since it also requires support for MessageClasses and is probably not interesting for someone just messing about.
## The Resources I'm Using 
Many of the concepts used i have first read in the great book "[Crafting Interpreters](https://craftinginterpreters.com/)" by Robert Nystrom. For the C++ part, I am basically only reading the material at [LearnCpp.com](https://www.learncpp.com/).

 
