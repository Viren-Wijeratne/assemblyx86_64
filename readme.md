- Use 
    nasm -f bin test.asm -o test_bin    //Assemble the code to a flat binary output without any extra information in 16-BIT mode
    nasm -f ELF test.asm -o test_elf    //Assemble the code to an ELF file
    
    hd test       //Look at the hexadecimal representation of the machine instruction (Hexdump can also be called with just "hexdump test" but the output is a bit different from using "hd")

- Anatomy of a IA-32 assembly instruction
    +-------------+--------+---------+-----+--------------+-----------+
    | Instruction | Opcode | MOD R/M | SIB | Displacement | Immediate |
    |   Prefix    |        |         |     |              |           |
    +-------------+--------+---------+-----+--------------+-----------+

 - Anatomy of Mod R/M
    +-----+--------------+-----+
    | Mod | Reg / Opcode | R/M |
    +-----+--------------+-----+
    7    6 5            3 2    0

     **Mod is a 2-bit field
    +----+---------------------------------------------------+
    | 00 | Memory addressing, generally without displacement |
    | 01 | Memory addressing with a 8-bit displacement       |
    | 10 | Memory addressing with a 32-bit displacement      |
    | 11 | Register-direct addressing                        |
    +----+---------------------------------------------------+

    - So for an instructions like;
        mov EAX, EBX        ;This is a direct register to register operation, therefore Mod = 11
        mov EAX, [EBX]      ;This is a memory address to register operation (Using the memory address stored in register EBX), Therefore the MOD field determines whether a displacement is included

    A displacement is simply a constant added to a base address.
    The below table are only illustrative values not real values
    +----+------------------------------------+
    | 00 | [EBX]                              |
    | 01 | [EBX + 10] (8-bit displacement)    |
    | 10 | [EBX + 1000] (32-bit displacement) |
    +----+------------------------------------+


**Reg/Opcode
    For 32-bit general-purpose registers, the 3-bit register encoding is:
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
    
**SIB (Scale Index Base)
    +----+-------+------+
    | SS | Index | Base |
    +----+-------+------+
    7   6 5     3  2      0
    - This byte follows the ModR/M byte if the assembly code definition is too long for the ModR/M alone to specify
    - This byte appears at specific instance such as when MOD indicates memory addressing and R/M is 100.
    
    So for an instruction like;
            MOV EAX, [EBX + ECX*4 + 16]
    
- Scale Factor(SS)
    +----+-------+
    | SS | Scale |
    +----+-------+
    | 00 |   1   |
    | 01 |   2   |
    | 10 |   4   |
    | 11 |   8   |
    +----+-------+
    
- Index (Index Register) => Uses the same encoding table used for the Reg/Opcode section, but the exception of value 100 which means there is no index register
- Base (Base Register) => Also uses the register encoding table, with special handling for certain combinations of MOD and BASE


- Example of a instruction where SIB an be observed:
    MOV EAX, [EBX + ECX*4 + 16]
- Machine code for this example: 8B 44 8B 10
- where;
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
    
    
    00 000 011
    
**Special Cases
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
    
    
