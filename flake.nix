{
  description = "Nix package management for the gbox framework";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = {
    nixpkgs,
    flake-utils,
    ...
  }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        gbpkgs = import ./nix/gbpkgs.nix { inherit system nixpkgs; };
        inherit (gbpkgs) gbox;
      in {
        packages.default = gbox.modules;
        devShells.default = gbpkgs.callPackage ./nix/devshell.nix { };
      });
}
