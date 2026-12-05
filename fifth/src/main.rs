use std::collections::HashSet;
use std::fs;
//i know jack all about rust so there was heavy LLM help with syntax
#[derive(Debug)]
enum Button {
    Append(u64),
    Mul(u64),
    Div(u64),
    Replace(String, String),
    Oct,
    Bksp,
}

fn parse_button(token: &str) -> Button {
    let s = token.trim_matches(|c| c == '[' || c == ']');
        match s {
            "oct" => Button::Oct,
            "bksp" => Button::Bksp,
            _ if s.starts_with('*') => Button::Mul(s[1..].parse().unwrap()),
            _ if s.starts_with('/') => Button::Div(s[1..].parse().unwrap()),
            _ if s.contains("->") => {
                let (from, to) = s.split_once("->").unwrap();
                Button::Replace(from.to_string(), to.to_string())
            }
            _ => Button::Append(s.parse().unwrap()),
        }
}
fn apply(button: &Button, value: u64) -> u64 {
    match button {
        Button::Append(a) => return (value.to_string()+ &a.to_string()).parse().unwrap(),
        Button::Mul(a) => return value*a,
        Button::Div(a) => return value/a,
        Button::Replace(from, to) => {
            let mut out = String::new();
            for i in value.to_string().chars(){
                if i.to_string() == *from {
                    out.push_str(to);
                }else{
                    out.push(i)
                }
            }
            return  out.parse().unwrap()

        }
        Button::Oct => format!("{:o}", value).parse().unwrap(),
        Button::Bksp => return value / 10,
    }
}

fn explore(value: u64, buttons: &[Button], seen: &mut HashSet<u64>) {

    if !seen.insert(value){return;}
        for button in buttons{
            let next = apply(button, value);
            if next<(9999+1) {
            explore(next, buttons, seen);
            }
        }
}



fn main() {
    let input = fs::read_to_string("5.txt").unwrap();
    let mut buttons: Vec<Button> = Vec::new();
    for token in input.split_whitespace() {
        buttons.push(parse_button(token));
    }
    let mut seen = HashSet::new();
    println!("{:?}", buttons);
    explore(0, &buttons, &mut seen);
    let total: u64 = seen.iter().sum();
    println!("{total}");
}
