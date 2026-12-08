/*
  Wrapper for gbpkgs to act like nixpkgs, so that we can continue forwarding a similar api

  Additionally, accepts a pinned nixpkgs for consumers that diverge from gbpkgs and gbox.

  By default, uses gbox's nixpkgs.
*/

{
  system,

  nixpkgs ?
    let
      lockFile = builtins.fromJSON (builtins.readFile ./flake.lock);
      nixpkgs_node = lockFile.nodes.${lockFile.nodes.root.inputs.nixpkgs};
    in
      fetchTree nixpkgs_node.locked,

  ...
}@args:
  import ./nix/gbpkgs.nix (args // { inherit nixpkgs; })
