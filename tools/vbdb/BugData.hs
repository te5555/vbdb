
{-# LANGUAGE NamedFieldPuns #-}
{-# LANGUAGE OverloadedStrings #-}

module Main where

import Note
import FindConfig
import Ifdefguards ( findIfdefPatterns )

import Control.Monad ( forM )
import Data.ByteString ( ByteString )
import Data.List ( group, sort, zipWith5, zipWith6 )
import System.Environment ( getArgs )


main :: IO ()
main = do
  args <- getArgs
  let arg0 = args!!0
  case arg0 of
       "tex-cfg5" -> onNotesM $ putStrLn . latexFeatureTable5
       "tex-cfg6" -> onNotesM $ putStrLn . latexFeatureTable6
       "chk" -> checkNotes
       "ty" -> onNotesPrint freqOfType
       "cc" -> onNotesPrint configCount
       "fc" -> onNotesPrint freqOfConfig
       "ffc" -> onNotesPrint freqOfFreqOfConfig
       "cl" -> onNotesPrintM configLoc
       "cd" -> onNotesPrintM locConfigDist
       "fp" -> onNotesPrint freqOfPcps
       "fl" -> onNotesPrint freqOfLoc0
       "ff" -> onNotesPrint freqOfFixin
          -- TODO: Use onBenchsM
       "ip" -> putStrLn . pp =<< freqOfIfpats
       _    -> error "Unknown command"

-- * LaTeX

latexFeatureTable5 :: [Note] -> String
latexFeatureTable5 ns = unlines $
   zipWith5 mkRow
      (fill $ map pp fs1)
      (fill $ map pp fs2)
      (fill $ map pp fs3)
      (fill $ map pp fs4)
      (fill $ map pp fs5)
  where mkRow :: String -> String -> String -> String -> String -> String
        mkRow a b c d e = a ++ " & " ++ b ++ " & " ++ c ++ " & " ++ d ++ " & " ++ e ++ "\\\\"
        fs :: [Config]
        fs = map fst $ freqOfConfig ns
        num = length fs
        colLen = ceiling(fromIntegral num / 5::Double)
        fill :: [String] -> [String]
        fill xs | length xs < colLen = xs ++ [""]
                | otherwise          = xs
        fs1, fs2, fs3, fs4, fs5 :: [Config]
        (fs1,fs') = splitAt colLen fs
        (fs2,fs'') = splitAt colLen fs'
        (fs3,fs''') = splitAt colLen fs''
        (fs4,fs5) =  splitAt colLen fs'''

latexFeatureTable6 :: [Note] -> String
latexFeatureTable6 ns = unlines $
   zipWith6 mkRow
      (fill $ map pp fs1)
      (fill $ map pp fs2)
      (fill $ map pp fs3)
      (fill $ map pp fs4)
      (fill $ map pp fs5)
      (fill $ map pp fs6)
  where mkRow :: String -> String -> String -> String -> String -> String -> String
        mkRow a b c d e f = a ++ " & " ++ b ++ " & " ++ c ++ " & " ++ d ++ " & " ++ e ++ " & " ++ f ++ "\\\\"
        fs :: [Config]
        fs = map fst $ freqOfConfig ns
        num = length fs
        colLen = ceiling(fromIntegral num / 6::Double)
        fill :: [String] -> [String]
        fill xs | length xs < colLen = xs ++ [""]
                | otherwise          = xs
        fs1, fs2, fs3, fs4, fs5 :: [Config]
        (fs1,fs') = splitAt colLen fs
        (fs2,fs'') = splitAt colLen fs'
        (fs3,fs''') = splitAt colLen fs''
        (fs4,fs'''') = splitAt colLen fs'''
        (fs5,fs6) =  splitAt colLen fs''''

-- * Stats

freqOfType :: [Note] -> [(Type,Int)]
freqOfType = count . map noteType

configCount :: [Note] -> [(Int,Int)]
configCount = count . map (length . noteConfigs)

freqOfConfig :: [Note] -> [(Config,Int)]
freqOfConfig = count . concatMap noteConfigs

freqOfPcps :: [Note] -> [(PcPat,Int)]
freqOfPcps ns = [ (pat,length pcs)
                | (pat,pcs) <- groupByPat configPats $ map notePc ns ]

freqOfFreqOfConfig :: [Note] -> [(Int,Int)]
freqOfFreqOfConfig = count . map snd . freqOfConfig

configLoc :: [Note] -> IO [(FilePath,Int)]
configLoc ns = do
  lss <- forM ns $ \n -> findConfigs (noteHash n) (noteConfigs n)
  let ls = concat lss
  return $ count ls

locConfigDist :: [Note] -> IO [(Int,Int)]
locConfigDist ns = do
  ds <- forM ns $ \n -> do
    ls <- findConfigs (noteHash n) (noteConfigs n)
    let nl0 = noteLoc0 n
        ls0 = map headPath $ stripQMarks ls
    return $ length $ filter (/= nl0) ls0
  return $ count ds
  where stripQMarks = map (dropWhile (== '?'))

freqOfLoc0 :: [Note] -> [(FilePath,Int)]
freqOfLoc0 = count . map noteLoc0

freqOfFixin :: [Note] -> [([FixedIn],Int)]
freqOfFixin = count . map noteFixed

freqOfIfpats :: IO [(PcPat,Int)]
freqOfIfpats = do
  pcs <- findIfdefPatterns
  return [ (pat,length pat_pcs) | (pat,pat_pcs) <- groupByPat ifdefPats pcs ]

-- * PC patterns

data PcPat = PcPat { pcpName :: !ByteString, pcpPred :: Pc -> Bool }
           | Other !Pc

instance PP PcPat where
  pp PcPat{pcpName}  = pp pcpName
  pp (Other pc)      = pp pc


configPats :: [PcPat]
configPats =
  [ PcPat "A" $ \pc -> case pc of
       [[Pos _]] -> True
       _         -> False
   , PcPat "A && B" $ \pc -> case pc of
       [[Pos _],[Pos _]] -> True
       _                 -> False
   , PcPat "A && B && C" $ \pc -> case pc of
       [[Pos _],[Pos _],[Pos _]] -> True
       _                         -> False
   , PcPat "A && B && C && D && E" $ \pc -> case pc of
       [[Pos _],[Pos _],[Pos _],[Pos _],[Pos _]] -> True
       _                                         -> False
   , PcPat "!A" $ \pc -> case pc of
       [[Neg _]] -> True
       _         -> False
   , PcPat "!A && !B" $ \pc -> case pc of
       [[Neg _],[Neg _]] -> True
       _                 -> False
   , PcPat "A && !B" $ \pc -> case pc of
       [[Pos _],[Neg _]] -> True
       [[Neg _],[Pos _]] -> True
       _                 -> False
   , PcPat "A && B && !C" $ \pc -> case pc of
       [[Pos _],[Pos _],[Neg _]] -> True
       _                         -> False
   , PcPat "A && B && C && !D" $ \pc -> case pc of
       [[Pos _],[Pos _],[Pos _],[Neg _]] -> True
       _                                 -> False
   , PcPat "A && B && C && D && !E" $ \pc -> case pc of
       [[Pos _],[Pos _],[Neg _],[Pos _],[Pos _]] -> True
       _                                         -> False
   , PcPat "A && !B && !C && !D && !E" $ \pc -> case pc of
       [[Neg _],[Pos _],[Neg _],[Neg _],[Neg _]] -> True
       _                                         -> False
   , PcPat "!A && (B || C)" $ \pc -> case pc of
       [[Pos _,Pos _],[Neg _]] -> True
       _                       -> False
   ]

pcpOther :: [PcPat] -> Pc -> Bool
pcpOther pcps pc = not $ or [ pcpPred pc | PcPat{pcpPred} <- pcps ]

groupByPat :: [PcPat] -> [Pc] -> [(PcPat,[Pc])]
groupByPat pcps pcs =
     [ (pcp,filter pcpPred pcs) | pcp@PcPat{pcpPred} <- pcps  ]
  ++ [ (Other pc,[pc])          | pc <- pcs, pcpOther pcps pc ]

-- * Ifdef guard patterns

ifdefPats :: [PcPat]
ifdefPats =
  [ PcPat "A" $ \pc -> case pc of
       [[Pos _]] -> True
       _         -> False
   , PcPat "A || B" $ \pc -> case pc of
       [[Pos _,Pos _]] -> True
       _               -> False
   , PcPat "A && B" $ \pc -> case pc of
       [[Pos _],[Pos _]] -> True
       _                 -> False
   , PcPat "A && B && C" $ \pc -> case pc of
       [[Pos _],[Pos _],[Pos _]] -> True
       _                         -> False
   , PcPat "!A" $ \pc -> case pc of
       [[Neg _]] -> True
       _         -> False
   , PcPat "!A && !B && !C" $ \pc -> case pc of
       [[Neg _],[Neg _],[Neg _]] -> True
       _                         -> False
   ]

-- * Utils

count :: Ord a => [a] -> [(a,Int)]
count xs = map head xss `zip` map length xss
  where xss = group $ sort xs

