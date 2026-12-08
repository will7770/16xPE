```mermaid
flowchart TD
    subgraph Assembly Mode ["-a (Assembler)"]
        A[Source File .asm] --> B[Lexer: Character to Token Stream]
        B --> C[Parser: Syntax & Template Validation]
        C --> D[Label Resolver: Address Mapping]
        D --> E[Code Generator: Binary Encoding]
        E --> F[(Output Binary .bin)]
    end

    subgraph Execution Mode ["-e (CPU Emulator)"]
        F --> G[Loader: Write to Instruction Memory]
        G --> H{Fetch-Decode-Execute Loop}
        H -->|Next Instruction| H
        H -->|KILL 0x0B| I[Halt Execution]
    end
```