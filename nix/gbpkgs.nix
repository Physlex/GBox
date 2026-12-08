{
  nixpkgs,
  system,
  config ? { },
  ...
}:
let
  gboxOverlay = final: prev: {
    microlog = final.callPackage ./packages/microlog.nix { };
    duck = final.callPackage ./packages/duck.nix { };
    gbpkgs = final;

    gbox = let
      lib = import ./lib { gbpkgs = final; };
      toolchain = lib.mkToolchain { target = system; };
      toolsConfig = lib.mkToolsConfig { inherit toolchain; };
    in {
      inherit toolchain lib toolsConfig;
      toolchains = final.callPackage ./packages/toolchains.nix { inherit (lib) mkToolchain; };
      modules = lib.parts { inherit toolchain; };
    };
  };
in
  import nixpkgs {
    inherit system config;
    overlays = [ gboxOverlay ];
  }
