#!/usr/bin/env python 

import os, subprocess, sys
import datetime

today = datetime.date.today()

njobs = 727 # Change for the wanted number of jobs
template = "crab_config_GS"

for path in subprocess.check_output("ls paths/", shell=True).decode("utf-8").splitlines():
    if not (path.endswith(".txt")):
        continue
    dataset = path[0: path.find(".")]
    
    if '2024' in path:
        year = '2024'

    dataset_slug = dataset[0:dataset.rfind('_')]

    with open(template + ".py", 'r') as f:
        new_file = f.read().replace("DATASET", dataset)
        new_file = new_file.replace("DATE", today.strftime("%d-%m-%Y"))
        new_file = new_file.replace("PSET", dataset_slug + '_SPS_13p6TeV_GS_' + year + "_cfg.py")
        new_file = new_file.replace("FILE", path)
        new_file = new_file.replace("NJOBS", str(njobs))

        with open(template + "_" + dataset + ".py", 'w') as nf:
            nf.write(new_file)
    os.system("crab submit -c " + template + "_" + dataset + ".py")
    os.rename("paths/" + path, "paths/" + path.replace(".txt", ".started"))
