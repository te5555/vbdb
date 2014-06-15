
module Ifdefguards
  ( findIfdefPatterns )
  where

import Note ( Pc, parsePc )

import qualified Data.ByteString.Char8 as BC
import           System.IO ( hGetContents )
import           System.Process
                 ( CreateProcess(..), StdStream(..)
                 , createProcess, shell
                 , waitForProcess
                 )

benchsdir = "/home/iago/phd/spl-bugs/simple/"

findIfdefPatterns :: IO [Pc]
findIfdefPatterns = grepIfdefs >>= return . map parseLine . lines

grepIfdefs :: IO String
grepIfdefs = do
  (_,Just out,_,ph) <- createProcess cmd{std_out=CreatePipe}
  waitForProcess ph
  hGetContents out
  where cmd = shell $ "egrep \"#(el)?if\" -R "
                        ++ benchsdir ++ "*.c"

parseLine :: String -> Pc
parseLine = parsePc . BC.pack . takeGuard . stripLoc
  where stripLoc = dropWhile (/= '#')
        takeGuard x = case break (== ' ') x of
          ("#ifndef",' ':guard)  -> '!' : guard
          (__________,' ':guard) -> guard
          _other                 -> error "Ifdefguards: parseLine"
