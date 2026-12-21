#!/bin/sh


# Gen Stage fcl
# GEN_FCL=/nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/gen/gen_protodunehd_muon_1GeV_dp5_apa2.fcl # Muon Track
# GEN_FCL=/nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/gen/gen_protodunehd_electron_1GeV_dp5.fcl    # Electron Shower  
GEN_FCL=/nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/gen/prod_cosmics_protodunehd.fcl             # Cosmic Ray + Radiologicals

# Reco Stage fcl
DETSIM_RECO_FCL=/nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/detsim_reco/standard_reco_protodunehd_MC_depofluxsplat.fcl # Traditional SP
# RECO_FCL=/nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/detsim_reco/standard_reco_protodunehd_MC_dnnroi.fcl # Traditional SP


# ==== LArSoft Commands ====
lar -n1 -c $GEN_FCL -o gen.root
lar -n1 -c /nfs/data/1/yujin/LArSoft-WireCell/fcl_sim/g4/standard_g4_protodunehd.fcl -s gen.root -o g4.root
# lar -n1 -c $DETSIM_RECO_FCL -s g4.root -o detsim.root


