# TODO: Refactor away from a monolithic application so we don't have to list global
# depdencies...
{
  sdl3,
  microlog,
  ...
}: {
  buildInputs = [ sdl3 microlog ];
  nativeBuildInputs = [ ];
}
