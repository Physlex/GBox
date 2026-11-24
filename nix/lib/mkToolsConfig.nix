{ toolchain }:
let
  clangd = ''
    cat > ./.clangd <<EOF
    CompileFlags:
      CompilationDatabase: build
      Add:
        - -I${toolchain.llvm.llvm.dev}/include
        - -I${toolchain.llvm.libclang.dev}/include
    Index:
      Background: Build
    EOF
  '';
  # TODO: -bugprone-reserved-identifier, -readability-identifier-naming cause a crash on
  # LLVM 21, need to update to 23 to fix that.
  clangTidy = ''
    cat > ./.clang-tidy <<EOF
    Checks: >
      -*,
      bugprone-*,
      performance-*,
      readability-*,
      cppcoreguidelines-*,
      clang-analyzer-*,
      -bugprone-easily-swappable-parameters,
      -bugprone-crtp-constructor-accessibility,
      -readability-identifier-length,
      -readability-else-after-return,
      -cppcoreguidelines-avoid-const-or-ref-data-members,
      -cppcoreguidelines-pro-type-vararg,
      -cppcoreguidelines-pro-bounds-pointer-arithmetic,
      -cppcoreguidelines-pro-bounds-constant-array-index,
      -cppcoreguidelines-pro-type-union-access,
      -cppcoreguidelines-pro-type-reinterpret-cast,
      -cppcoreguidelines-special-member-functions,
      -readability-redundant-declaration,
      -cppcoreguidelines-non-private-member-variables-in-classes,
      -bugprone-reserved-identifier,
      -readability-identifier-naming,

    CheckOptions:
      readability-identifier-length.MinimumVariableNameLength: 2

    HeaderFilterRegex: '(apps|examples|libs)/.*'

    WarningsAsErrors: '*'
    EOF
  '';
in {
  config = ''
    ${clangd}
    ${clangTidy}
  '';
}
