{
  stdenv,
  fetchzip,
  ...
}:
let
  microLogArgs = rec {
    pname = "microlog";
    version = "7.1.1";

    src = fetchzip {
      url = "https://github.com/an-dr/microlog/releases/download/v${version}/microlog-${version}-cmake.zip";
      hash = "sha256-/Ae43Z+/t+C7uyS/RIhusdFB1wiBEVZDyKElSTIWb8A=";
    };

    dontConfigure = true;
    dontBuild = true;

    installPhase = ''
      cp -r . $out
    '';
  };
in
  stdenv.mkDerivation microLogArgs
