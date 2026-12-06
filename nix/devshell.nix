{
  gbpkgs,
  gbox,
  ...
}@args:
let
  shellArgs = {
    inherit (gbox) toolchain;
  
    buildInputs = with gbpkgs; [
      sdl3
      microlog
    ];

    nativeBuildInputs = with gbpkgs; [
      pre-commit
      gdb
      nixd
      duck
    ];
  
    shellHook = ''
      ${gbox.toolsConfig}
      echo "Nix gbox-mono development environment initialized."
    '';
  };
in
  gbox.lib.mkShell shellArgs // args
