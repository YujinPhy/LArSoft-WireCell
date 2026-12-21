#!/bin/sh

listfile=list_femb_s1.txt

skip_num=(28 25 33 8 34)

source /cvmfs/dune.opensciencegrid.org/products/dune/setup_dune.sh

setup  dunesw v10_10_02d00 -q e26:prof


#export WIRECELL_PATH=/exp/dune/data/users/xning/proto-dune-hd/SignalProcessing/filt_resp/wire-cell-cfg:$WIRECELL_PATH
export WIRECELL_PATH=/exp/dune/data/users/hnam/img_test/wire-cell-toolkit:$WIRECELL_PATH
#export LD_LIBRARY_PATH=/exp/dune/data/users/xning/proto-dune-hd/SignalProcessing/filt_resp/wire-cell-toolkit/install/lib/:$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/exp/dune/app/users/hnam/opt/lib:$LD_LIBRARY_PATH


cat $listfile | while read line
do

    filename=$line

for j in {0..0}
do 

folder=./test/


lar -n 1 --nskip 3 -c /exp/dune/data/users/xning/proto-dune-hd/SignalProcessing/imaging/standard_reco_stage2_calibration_protodunehd_keepup_img.fcl $filename

source /exp/dune/app/users/jjo/venv/bin/activate
python wct-img-2-bee-hd.py clusters-apa-apa0-ms-active.tar.gz clusters-apa-apa1-ms-active.tar.gz clusters-apa-apa2-ms-active.tar.gz clusters-apa-apa3-ms-active.tar.gz
deactivate

zip -r upload data

./upload-to-bee.sh upload.zip 

done


