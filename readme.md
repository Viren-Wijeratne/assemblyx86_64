## Use 
    nasm -f bin test.asm -o test_bin    ;Assemble the code to a flat binary output without any extra information in 16-BIT mode
    nasm -f ELF test.asm -o test_elf    ;Assemble the code to an ELF file
    hd test       ;Look at the hexadecimal representation of the machine instruction (Hexdump can also be called with just "hexdump test" but the output is a bit different from using "hd")

## Anatomy of a IA-32 assembly instruction
    +-------------+--------+---------+-----+--------------+-----------+
    | Instruction | Opcode | MOD R/M | SIB | Displacement | Immediate |
    |   Prefix    |        |         |     |              |           |
    +-------------+--------+---------+-----+--------------+-----------+

## Anatomy of Mod R/M
    +-----+--------------+-----+
    | Mod | Reg / Opcode | R/M |
    +-----+--------------+-----+
    7    6 5            3 2    0

# Mod
- Mod is a 2-bit field
    +----+---------------------------------------------------+
    | 00 | Memory addressing, generally without displacement |
    | 01 | Memory addressing with a 8-bit displacement       |
    | 10 | Memory addressing with a 32-bit displacement      |
    | 11 | Register-direct addressing                        |
    +----+---------------------------------------------------+

- So for an instructions like;
        mov EAX, EBX        ;This is a direct register to register operation, therefore Mod = 11
        mov EAX, [EBX]      ;This is a memory address to register operation (Using the memory address stored in register EBX), Therefore the MOD field determines whether a displacement is included

- A displacement is simply a constant added to a base address.
- The below table are only illustrative values not real values:
    +----+------------------------------------+
    | 00 | [EBX]                              |
    | 01 | [EBX + 10] (8-bit displacement)    |
    | 10 | [EBX + 1000] (32-bit displacement) |
    +----+------------------------------------+


# Reg/Opcode
- For 32-bit general-purpose registers, the 3-bit register encoding is:
    +--------+----------+
    | Binary | Register |
    +--------+----------+
    |   000  |   EAX    |
    |   001  |   ECX    |
    |   010  |   EDX    |
    |   011  |   EBX    |
    |   100  |   ESP    |
    |   101  |   EBP    |
    |   110  |   ESI    |
    |   111  |   EDI    |
    +--------+----------+

- Reg generally identifies a register operand

# R/M
- R/M identifies a register when MOD is 11, or a memory-addressing form otherwise
- Example mov EAX, EBX
        machine code: 89 D8     ;D8 is the opcode
- For this opcode, the instruction format is:
        MOV r/32, r32       ;This means the Reg field identifies the source register, while R/M identifies the destination operand
- The second by is the ModR/M byte
    D8 = 11011000

    11  011 000
    MOD REG R/M

    MOD = 11  => Register Direct accessing
    REG = 011 => EBX
    R/M = 000 => EAX

- Order of the operands comes from the opcode's definition, not from the ModR/M byte itself, therefore ModR/M doesn't independently tell you which operand is the source or destination. 
- The opcode determines that    eg: MOV EAX, EBX

- **When Mod = 00 and R/M = 100 the processor knows there will be a following SIB byte with extra information**


## SIB (Scale Index Base)
    +----+-------+------+
    | SS | Index | Base |
    +----+-------+------+
    7   6 5     3  2      0
    
- This byte follows the ModR/M byte if the assembly code definition is too long for the ModR/M alone to specify
- This byte appears at specific instance such as when MOD indicates memory addressing and R/M is 100.

# Scale
- SS => Specifies the scale factor applied to the index register
    +----+-------+
    | SS | Scale |
    +----+-------+
    | 00 |   1   |
    | 01 |   2   |
    | 10 |   4   |
    | 11 |   8   |
    +----+-------+
    
- SS is particularly useful when accessing arrays containing elements of different sizes.
- For examaple consider an array of 32-bit integers, each elemnt occupy 4 bytes
    - Suppose: EBX contains the starting address of array
               ECX contains the array index
    - To access the 5th element of the array(assuming zero-indexing):
               EA = EBX + (ECX * 4)     ;Goto address at EBX where the array starts, step forward (4 * 4) memory addresses for the beginning of the 5th element
    - The scale factor of 4 saves us from having to explicitly multiply ECX before accessing memory
- Similar examples:
    - Access a byte array
        MOV AL, [EBX + ECX*1]

    - Access a 16-bit integer array
        MOV AX, [EBX + ECX*2]

    - Access a 32-bit integer array
        MOV EAX, [EBX + ECX*4]

    - Access a 64-bit integer array using a memory address with scale 8
        MOV EAX, [EBX + ECX*8]
- The final example still loads only 32 bits into EAX. The scale factor describes address calculation, not operand size.

# Index
- Index (Index Register) => Identifies the index register. Uses the same encoding table used for the Reg/Opcode section 
- INDEX is three bits wide and identifies the register whose value gets multiplied by the scale factor.
- But the exception of value 100 which means there is no index register (That means ESP cannot be used as an index register in a SIB byte according to the 32-bit encoding table used for the Reg/Opcode section)
    What this means is that suppose this example:
            MOV EAX, [EBX + ECX*4]      Base: EBX   Index: ECX  Scale: 4(10)
- Now consider
            MOV EAX, [EBX]              Base: EBX   Index: none  Scale: 1(00)
    - There is no index register here.
    - We can represent that using INDEX = 100
    - **The SS field is ignored when there is no index, so it is conventionally encoded as 00**

# Base
- Base (Base Register) => Identifies the base register. 
- Base also uses the register encoding table, with special handling for certain combinations of MOD and BASE
- **When MOD in the ModR/M byte is 00 and BASE in SIB is 101, it means there is no base register**
- Instead, the address is calculated using the displacement and optional index, this is a special encoding rule
- For example:
        MOV EAX, [ECX*4 + 1000]
    - There is no base register
    - ECX is the index register
    - The scale is 4
    - The displacement is 1000
    - Therefore EA = (ECX * 4) + 1000
- One thing to remember: this special interpretation only applies when MOD is 00, when MOD is 01 or 10, BASE = 101 identifies EBP normally.    
      
- Suppose the 4 sceanarios:
        MOV EAX, [EBX]
        MOV EAX, [EBX + ECX]
        MOV EAX, [EBX + 8]
        MOV EAX, [EBX + ECX*4 + 8]
- The first 2 assembly instructions can be represented only by using the ModR/M byte alone
- But the second 2 assembly instructions need extra space for the memory address calculation there ModR/M alone is not enough, so the SIB byte is used for this

 Effective Address(EA) = (SCALE * INDEX) + BASE + DISPLACEMENT      ;small address-generation formula encoded directly into the instruction
 

- So for an instruction like:
        MOV EAX, [EBX + ECX*4 + 16]

- Example of a instruction where SIB an be observed:
    MOV EAX, [EBX + ECX*4 + 16]
- Machine code for this example: 8B 44 8B 10
    +-------+---------------------------------+
    | Bytes |            Purpose              |
    +-------+---------------------------------+
    |  8B   | OPCODE: MOV r32, r/m32          |
    |  44   | ModR/M                          |
    |  8B   | SIB                             |
    |  10   | *-bit displacement (16 decimal) |
    +-------+---------------------------------+
    
    ModR/M = 44 = 01000100
    MOD 01  = Memory address with 8-bit displacement
    REG 000 = EAX
    R/M 100 = A SIB byte follows
    
    SIB = 8B = 10001011
    SS 10     = Scale Factor 4
    Index 001 = ECX
    BASE 011  = EBX
    
    The Displacement = 10H = 16 decimal
    
    So the processor calculates the effective address: EAX = EBX + (ECX * 4) + 16

## Special Cases
- Special interpretations in 32-bit address mode
    +-----+-----+------------------------------------------------------------------------+
    | MOD | R/M |                                Case                                    |
    +-----+-----+------------------------------------------------------------------------+
    | 00  | 101 | A 32-bit displacement with no base registers (absolute memory address) |
    | 00  | 100 | SIB byte follows                                                       |
    | 01  | 100 | SIB byte follows, then a 8-bit displacement                            |
    | 10  | 100 | SIB byte follows, then a 32-bit displacement                           |
    +-----+-----+------------------------------------------------------------------------+
- Also a displacement of 8-bits is sign-extended before being added to the effective address. This allows offsets such as [EBP - 4]
- These tables assume 32-bit addressing mode. IA-32 also supports 16-bit addressing forms, and the interpretation of R/M changes when the address-size attribute is 16 bits.
    
- All of this explanation assumes 32-bit addressing mode. IA-32 also supports 16-bit addressing, which has different ModR/M addressing combinations and does not use SIB

- Always check the opcode format. eg: opcode 8B and 89 both represent MOV, 
                                    - 8B Source Destination
                                    - 89 Destination Source
- So always refer to the Intel® 64 and IA-32 Architectures Software Developer's Manual Combined Volumes 2A, 2B, 2C, and 2D: Instruction Set Reference, A-Z Chapter 3 onwards for detailed information about assembly instruction
    
# Calculating negative displacement
- Suppose you want to represent -8
- First convert positive decimal -> binary
    8 => 00001000
- Then invert the all the bits
    00001000 => 11110111
- then add 1 to the inverted bits
    11110111
    +      1
    --------
    11111000 
   =========


































