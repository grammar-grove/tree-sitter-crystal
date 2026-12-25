# tree-sitter-crystal

[![CI](https://github.com/grammar-grove/tree-sitter-crystal/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-crystal/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for Crystal, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [keidax/tree-sitter-crystal](https://github.com/keidax/tree-sitter-crystal) and detached from its fork network. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

The grammar reads a source file as written, without expanding macros. A `{% %}` tag is skipped wherever it stands and a
`{{ }}` expression is read as a value or a name, so these leave an `ERROR` node:

- `{% %}` tags that give alternatives for one part of a construct: a different value per branch after `=`, `(` or an
  operator, two `def` headers closed by one `end`, or branches of bare list elements. The branches are read one after
  the other; representing them would need the macro language as part of the tree.
- Macro expressions standing for syntax: an operator (`a {{ op }} b`), several parameters or elements at once, or the
  first argument of a call without parentheses (`{{ name.id }} a, b`).
- Escaped macro tags (`\{% %}`) spread over several lines.

Outside macros:

- A comma that ends a line after the arguments of a call without parentheses, inside a tuple or hash
  (`{a, b.read Int32,` then `}`), is read as continuing the arguments.
- `return {a, b}` after `||`, where the brace is read as a block. Write `return({a, b})`.

The body of a `macro` is a template and is one `macro_body` token.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream authors' copyright retained.
