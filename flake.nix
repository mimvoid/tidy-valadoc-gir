{
  description = "Flake for tidy-valadoc-gir";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";

  outputs = { self, nixpkgs }:
    let
      allSystems = nixpkgs.lib.genAttrs nixpkgs.lib.platforms.all;
      toSystems = passPkgs: allSystems (system: passPkgs (import nixpkgs { inherit system; }));
    in
    {
      devShells = toSystems (pkgs: {
        name = "tidy-valadoc-gir";

        default = pkgs.mkShell {
          nativeBuildInputs = with pkgs; [
            pkg-config
            meson
            ninja
          ];

          packages =
            let
              libxml2 = pkgs.callPackage ./nix/libxml2.nix { };
            in
            [
              pkgs.clang-tools
              pkgs.gdb
              libxml2
            ];
        };
      });
    };
}
