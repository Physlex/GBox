{
  gbpkgs,
  ...
}: {
  mkToolchain = gbpkgs.callPackage ./mkToolchain.nix { };
  mkShell = gbpkgs.callPackage ./mkShell.nix { };
  mkGbDerivation = gbpkgs.callPackage ./mkGbDerivation.nix { };
  mkToolsConfig = import ./mkToolsConfig.nix;
  parts = gbpkgs.callPackage ./parts.nix { };
  deps = gbpkgs.callPackage ./deps.nix { };
}
