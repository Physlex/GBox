# TODO: Refactor so that we no longer have one monolithic derivation...
{
  callPackage,
  stdenv,
  ...
}:
let
  deps = callPackage ./deps.nix { };
in {
  toolchain
}:
  stdenv.mkDerivation {
    pname = "gbox-mono";
    version = "0.1.0";
    src = ../../.;
  
    nativeBuildInputs = toolchain.nativeBuildInputs ++ deps.nativeBuildInputs;
    buildInputs = toolchain.buildInputs ++ deps.buildInputs;
  
    configurePhase = toolchain.mkConfigurePhase {
      extraFlags = [
        "-DCMAKE_INSTALL_PREFIX=$out"
        "-DCMAKE_INSTALL_LIBDIR=lib"
      ];
    };
  
    buildPhase = "ninja -C build";
    installPhase = "ninja -C build install";
  }
