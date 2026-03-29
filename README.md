# BOOLEAN MODEL 

## How to run

- Compile : g++ -I./include src/*.cpp -o model.exe
- Run : model.exe

## Assumptions

- Queries are evaluated left-to-right
- Parentheses are supported
- Document IDs start from 0
- Both index terms and query terms go through the same stemmer, so results are consistent
- Positions are stored as actual positions ( before stopword removal)
- Text is lowercased before indexing and querying
- Tokenization splits on spaces; punctuation (`.`, `,`, `:`, etc.) is stripped
- Query with Compound words as `-` or `_` keep only the first part: `long-run` -> `long`, `plane_set` -> `plane`

## Rules

- Queries are case-insensitive
- Terms/operators must be space-separated
- Supported operators: `AND`, `OR`, `NOT`

- Proximity queries format: `term1 term2 /k` where k is a positive integer
- Phrase queries format: `" terms `" ie wrap in `""`


## Notes

- Custom Porter Stemmer- minor differences from standard may occur (e.g it stems `plane` -> `plan`)
- Proximity query "/k" searches for exact "k" distance between terms (as interpreted from provided queries)

