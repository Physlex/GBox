{
  description = "gbox monorepo full platform usage example";

  inputs = {
    flake-utils.url = "github:numtide/flake-utils";
    gbpkgs.url = "../.."; # A real consumer would use: github:user/gbox
  };

  outputs = {
    flake-utils,
    gbpkgs,
    ...
  }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import gbpkgs { inherit system; };
        inherit (pkgs) gbox;
      in {
        packages.default = gbox.lib.mkGbDerivation {
          pname = "ex-app-loop";
          version = "0.1.0";
          src = ./.;
          target = system;

          installPhase = ''
            mkdir -p $out/examples/bin
            cp build/bin/app_loop $out/examples/bin/
          '';
        };

        devShells.default = gbox.lib.mkShell {
          toolchain = gbox.toolchain;
          buildInputs = [ gbox.modules ];
        };
      });
}
