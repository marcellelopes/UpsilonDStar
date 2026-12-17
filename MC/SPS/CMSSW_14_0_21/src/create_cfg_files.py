import os, sys

lhe_file = 'results.lhe'
run_lhe_step = True
fragment = 'Configuration/GenProduction/python/Upsilon_9to100_Dstar_SPS_13p6TeV_GS_cfi.py'
run_only_gen = False
fragment_cfg_name = fragment[fragment.rfind('/')+1:fragment.find('_cfi')]
nevt = 500

no_gs_cmssw_version = {
    '2024': '15_0_2',
}

cmsdriver_lhe_cmd = {
    '2024': f'cmsDriver.py Configuration/GenProduction/python/hadronizer.py --python_filename LHE_2024_cfg.py --mc --eventcontent LHE --datatier LHE --conditions 140X_mcRun3_2024_realistic_v26 --step NONE --era Run3_2024 --filein file:{lhe_file} --fileout file:LHE_2024.root --no_exec -n {nevt}',
}

cmsdriver_gs_cmd = {
    '2024': f'cmsDriver.py {fragment} --python_filename {fragment_cfg_name}_2024_cfg.py --mc --eventcontent RAWSIM --datatier GEN-SIM --conditions 140X_mcRun3_2024_realistic_v26 --beamspot DBrealistic --step GEN,SIM --nThreads 1 --geometry DB:Extended --era Run3_2024 --filein file:LHE_2024.root --fileout file:GS_2024.root --no_exec -n -1',
}

cmsdriver_dr_cmd = {
    '2024': f'cmsDriver.py --python_filename DR_2024_cfg.py --mc --eventcontent PREMIXRAW --datatier GEN-SIM-DIGI --conditions 140X_mcRun3_2024_realistic_v26 --step DIGI,DATAMIX,L1,DIGI2RAW --procModifiers premix_stage2 --nThreads 1 --geometry DB:Extended --datamix PreMix --era Run3_2024  --filein file:GS_2024.root --fileout file:DR_2024.root --no_exec -n -1 --pileup_input "dbs:/Neutrino_E-10_gun/RunIIISummer24PrePremix-Premixlib2024_140X_mcRun3_2024_realistic_v26-v1/PREMIX"',
}

cmsdriver_hlt_cmd = {
    '2024': f'cmsDriver.py --python_filename HLT_2024_cfg.py --mc --eventcontent RAWSIM --datatier GEN-SIM-RAW --conditions 140X_mcRun3_2024_realistic_v26 --customise_commands "process.source.bypassVersionCheck = cms.untracked.bool(True)" --step HLT:2024v14 --nThreads 1 --geometry DB:Extended --era Run3_2024  --filein file:DR_2024.root --fileout file:HLT_2024.root --no_exec -n -1',
}


cmsdriver_aod_cmd = {
    '2024': f'cmsDriver.py --python_filename AOD_2024_cfg.py --mc --eventcontent AODSIM --datatier AODSIM --conditions 140X_mcRun3_2024_realistic_v26 --step RAW2DIGI,L1Reco,RECO,RECOSIM --nThreads 1 --geometry DB:Extended --era Run3_2024  --filein file:HLT_2024.root --fileout file:AOD_2024.root --no_exec -n -1',
}

cmsdriver_miniaod_cmd = {
    '2024': f'cmsDriver.py --filein file:AOD_2024.root --fileout file:MiniAOD_2024.root --mc --eventcontent MINIAODSIM --datatier MINIAODSIM --conditions 150X_mcRun3_2024_realistic_v2 --step PAT --nThreads 1 --geometry DB:Extended --era Run3_2024 --python_filename miniAOD_2024_cfg.py -n -1 --no_exec'
}

years = ['2024']

def run_command(command):
    err = os.system(command)
    if err != 0:
        print(f'Found an error during the command: {err}')
        print(f'Check the files and commands and retry')
        sys.exit(1)

for year in years:
    print(f'Creating files for year {year}')

    if run_lhe_step:
        print(f'Beginning the LHE step for year: {year}')
        run_command(f'cmsenv && {cmsdriver_lhe_cmd[year]}')
        run_command(f'cmsenv && cmsRun LHE_{year}_cfg.py')

    print(f'Beginning the GS step for year: {year}')
    run_command(f'cmsenv && {cmsdriver_gs_cmd[year]}')
    run_command(f'cmsenv && cmsRun {fragment_cfg_name}_{year}_cfg.py')

    if run_only_gen:
        continue

    print(f'Beginning the DR step for year: {year}')
    run_command(f'cmsenv && {cmsdriver_dr_cmd[year]}')
    run_command(f'cmsenv && cmsRun DR_{year}_cfg.py')

    print(f'Beginning the HLT step for year: {year}')
    run_command(f'cmsenv && {cmsdriver_hlt_cmd[year]}')
    run_command(f'cmsenv && cmsRun HLT_{year}_cfg.py')

    print(f'Beginning the AOD step for year: {year}')
    run_command(f'cmsenv && {cmsdriver_aod_cmd[year]}')
    run_command(f'cmsRun AOD_{year}_cfg.py')

    os.system(f'cp AOD_{year}.root ../../CMSSW_{no_gs_cmssw_version[year]}/src/.')
    os.system(f'cd ../../CMSSW_{no_gs_cmssw_version[year]}/src/.')
    print(f'Beginning the miniAOD step for year: {year}')
    run_command(f'cmsenv && {cmsdriver_miniaod_cmd[year]}')
    run_command(f'cmsRun miniAOD_{year}_cfg.py')

    print(f'Finished all chain for year: {year}')
    
