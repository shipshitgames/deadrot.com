import { SignUp } from "@clerk/nextjs";

import { authEnabled } from "@/lib/access";

export const metadata = { title: "Enlist" };

export default function SignUpPage() {
  return (
    <main className="page-gutter grid min-h-screen place-items-center pb-16 pt-24">
      {authEnabled ? <SignUp /> : <p className="text-lg text-muted-foreground">Sign-up is not configured yet.</p>}
    </main>
  );
}
