{
  lib,
  runCommand,
  libxml2,
}:
let
  libxml2-dev = lib.attrsets.getDev libxml2;
in
# Move the include directory from libxml2 to libxml
runCommand "libxml2i"
  {
    buildInputs = [ libxml2 ];
  }
  ''
    mkdir -p $out
    mkdir -p $out/include
    cp -t $out -r ${libxml2-dev}/bin ${libxml2-dev}/lib ${libxml2-dev}/nix-support
    cp -r ${libxml2-dev}/include/libxml2/libxml $out/include
  ''
