```mermaid
flowchart TD
    subgraph AssemblyMode ["&nbsp;-a (Assembler)&nbsp;"]
        A["Source File (.asm)"] --> B["Lexer:<br/>Character to Token Stream"]
        B --> C["Parser:<br/>Syntax & Template Validation"]
        C --> D["Label Resolver:<br/>Address Mapping"]
        D --> E["Code Generator:<br/>Binary Encoding"]
        E --> F[("Output Binary (.bin)")]
    end

    subgraph ExecutionMode ["&nbsp;-e (CPU Emulator)&nbsp;"]
        F --> G["Loader:<br/>Write to Instruction Memory"]
        G --> H{"Fetch-Decode<br/>Execute Loop"}
        H -->|"Next Instruction"| H
        H -->|"KILL 0x0B"| I["Halt Execution"]
    end

```