use std::fs;
use std::io;

fn parse(token: &str) -> u8 {
    if token.starts_with("0x") {
        return u8::from_str_radix(token.trim_start_matches("0x"), 16).unwrap();
    }

    match token {
        // registers
        "A" => 0,
        "B" => 1,
        "C" => 2,
        "D" => 3,

        "X" => 4,
        "Y" => 5,

        // opcodes
        "RESET" => 0x01,
        "SHOW" => 0x02,

        "INC" => 0x03,
        "DEC" => 0x04,

        "MOV" => 0x05,
        "RMOV" => 0x06,

        "ADD" => 0x07,
        "RADD" => 0x08,
        "SUB" => 0x09,
        "RSUB" => 0x0a,
        "MUL" => 0x0b,
        "RMUL" => 0x0c,
        "DIV" => 0x0d,
        "RDIV" => 0x0e,

        "STORE" => 0x0f,
        "LOAD" => 0x10,

        "JUMP" => 0x11,

        "CMP" => 0x12,
        "RCMP" => 0x13,

        "JEQ" => 0x14,
        "JNEQ" => 0x15,

        "BYE" => return 0xff,
        _ => return 0x00,
    }
}

fn main() {
    println!("Enter file name: asrc/<name>.asm");

    // constructing path
    let mut input = String::new();

    io::stdin().read_line(&mut input).unwrap();

    let path = format!("asrc/{}.asm", input.trim());
    let out = format!("bin/{}.bin", input.trim());

    println!("== Compiling: {path}...");

    let code = fs::read_to_string(path).expect("Could not find source file");
    let mut program: Vec<u8> = Vec::new();

    // parsing
    // split into lines
    for line in code.split("\n") {
        // skip comments
        if !line.starts_with("#") {
            // and sparate instructions
            for istr in line.split(" ") {
                let byte = parse(istr);

                program.push(byte);
                println!("{:<8} => {:02X}", istr, byte);
            }
        }
    }

    println!("== Writing to {}", &out);
    fs::write(&out, &program).expect("Could not make binary!");

    println!("== Done!");
}
