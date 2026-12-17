from CRABClient.UserUtilities import config
import getpass

config = config()
config.General.requestName = 'miniAOD_DATASET_DATE'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True

config.JobType.pluginName = 'Analysis' 
config.JobType.psetName = 'config/PSET'
config.JobType.numCores = 1
config.JobType.maxMemoryMB = 3000

config.Data.outputDatasetTag = 'DATASET'
config.Data.userInputFiles = open('paths/FILE').readlines()
config.Data.inputDBS = 'phys03'
#config.Data.publishDBS = 'phys03'
config.Data.splitting = 'FileBased'
config.Data.unitsPerJob = 1
config.Data.totalUnits = 724
config.Data.publication = False
config.Data.outputPrimaryDataset = 'CRAB_PrivateMC_2024'

config.Site.whitelist = ['T2_CH_CERN']
#config.Site.storageSite = 'T2_BR_UERJ'
config.Site.storageSite = 'T3_CH_CERNBOX'
#config.Site.storageSite = 'T2_US_Caltech'
config.Data.outLFNDirBase = '/store/user/mlopesdo/'
